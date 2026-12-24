/**
 * Modulino LED Matrix + Sensors + Christmas Messages, Animations and Carols + Buzzer
 */
#include "ArduinoGraphics.h"
#include <Arduino_Modulino.h>
#include "Modulino_LED_Matrix.h"
#include "LEDMatrixGallery.h"
#include "matrix_collection.h"
#include "christmas_animations.h"
#include "christmas_carols.h"
#include <math.h>

// --- TASK SCHEDULING TIMERS ---
unsigned long lastScrollTime = 0;
unsigned long lastHeatwaveTime = 0;
unsigned long lastThermoTime = 0;

int scrollSpeed = 70; // ms per column of the messages

// --- BUTTON STATE TRACKING ---
constexpr unsigned long BUTTON_POLL_MS = 25;   // leaves the I2C bus free for the music
constexpr unsigned long LONG_PRESS_MS = 700;
unsigned long lastButtonPoll = 0;
bool rawState[3] = {false, false, false};      // last reading of each button
bool buttonState[3] = {false, false, false};   // reading confirmed twice in a row
bool lastStateB = false;
bool lastStateA = false;
bool lastStateC = false;
unsigned long btnCPressStart = 0;
bool btnCHandledLong = false;

// --- CHRISTMAS MESSAGES (Button B) STATE ---
int messageStep = 0;          // scroll position of the message
int messageIndex = -1;        // which message is scrolling
uint32_t messagesShown = 0;   // one bit per message already shown in this round
// A random wait between one message and the next, so they are not overwhelming
constexpr unsigned long MESSAGE_WAIT_MIN_MS = 10000;
constexpr unsigned long MESSAGE_WAIT_MAX_MS = 180000;
bool messageWaiting = false;
unsigned long messageWaitStart = 0;
unsigned long messageWait = 0;

// --- CHRISTMAS ANIMATIONS (Button C) STATE ---
unsigned long lastAnimTime = 0;
int showFrame = 0;            // frames since the current show started
int showScene = -1;           // scene across the 3 matrices, or -1 = one tile on each matrix
int showTiles[3] = {0, 0, 0}; // the tiles, left to right
uint32_t showSeed = 0;

// --- CAROL PLAYER (long press on Button C) STATE ---
constexpr int REPEAT_GAP_MS = 35;              // between two equal notes, so they are heard apart
constexpr int OVERLAP_MS = 80;                 // a note rings until the next one replaces it
constexpr unsigned long NOTE_REFRESH_MS = 15;  // how often the sounding note is sent again
constexpr int BUS_QUIET_US = 400;              // free bus before and after a message to the buzzer
bool carolPlaying = false;
int carolIndex = -1;
const char* carolPos = nullptr;                // where the next note is read from
bool carolHasNext = false;
unsigned long nextNoteAt = 0;
uint16_t soundFreq = 0;                        // the note sounding now
unsigned long soundSent = 0;
unsigned long soundEnd = 0;

// --- COUNTDOWN & BLINKING STATE (Kept available for custom triggers) ---
bool isCountdownActive = false;
unsigned long countdownStartTime = 0;
int lastCountdownSecond = -1;
bool isGoBlinkingActive = false;
unsigned long goBlinkStartTime = 0;
bool goIsCurrentlyOn = false;

// --- NON-BLOCKING VIBRATION PULSES ---
constexpr int STARTUP_VIBRATIONS = 3;  // pulses when the hat powers on

// --- BUTTON BEEPS (Modulino Buzzer) ---
// A short beep on each press; pitch rises A -> B -> C so each button sounds different
constexpr int BEEP_MS = 60;
constexpr int BEEP_A_HZ = 880;
constexpr int BEEP_B_HZ = 1320;
constexpr int BEEP_C_HZ = 1760;
int pendingVibrations = 0;
bool vibroState = false;
unsigned long lastVibroToggleTime = 0;
constexpr unsigned long VIBRO_ON_MS  = 200; 
constexpr unsigned long VIBRO_OFF_MS = 300; 

// --- FORCE STRUCT DEFINITIONS TO THE TOP ---
struct MatrixFrame {
    uint32_t data[4];
};

// Map ALL uppercase letters (A-Z) and numbers (0-9)
constexpr uint8_t getCharCol(char c, int col) {
    if (col >= 5) return 0x00; 
    if (c >= 'a' && c <= 'z') c -= 32; 
    
    switch (c) {
        case '0': { uint8_t f[] = {0xFF, 0x81, 0x81, 0x81, 0xFF}; return f[col]; }
        case '1': { uint8_t f[] = {0x80, 0x82, 0xFF, 0x80, 0x80}; return f[col]; }
        case '2': { uint8_t f[] = {0xC2, 0xA1, 0x91, 0x89, 0x86}; return f[col]; }
        case '3': { uint8_t f[] = {0x42, 0x81, 0x89, 0x89, 0x76}; return f[col]; }
        case '4': { uint8_t f[] = {0x18, 0x14, 0x12, 0xFF, 0x10}; return f[col]; }
        case '5': { uint8_t f[] = {0x4F, 0x89, 0x89, 0x89, 0x71}; return f[col]; }
        case '6': { uint8_t f[] = {0x7E, 0x89, 0x89, 0x89, 0x70}; return f[col]; }
        case '7': { uint8_t f[] = {0x01, 0x01, 0x01, 0x01, 0xFF}; return f[col]; }
        case '8': { uint8_t f[] = {0x76, 0x89, 0x89, 0x89, 0x76}; return f[col]; }
        case '9': { uint8_t f[] = {0x0E, 0x11, 0x11, 0x11, 0xFF}; return f[col]; }
        case 'A': { uint8_t f[] = {0xFE, 0x09, 0x09, 0x09, 0xFE}; return f[col]; }
        case 'B': { uint8_t f[] = {0xFF, 0x89, 0x89, 0x89, 0x76}; return f[col]; }
        case 'C': { uint8_t f[] = {0x7E, 0x81, 0x81, 0x81, 0x42}; return f[col]; }
        case 'D': { uint8_t f[] = {0xFF, 0x81, 0x81, 0x81, 0x7E}; return f[col]; }
        case 'E': { uint8_t f[] = {0xFF, 0x89, 0x89, 0x89, 0x81}; return f[col]; }
        case 'F': { uint8_t f[] = {0xFF, 0x09, 0x09, 0x09, 0x01}; return f[col]; }
        case 'G': { uint8_t f[] = {0x7E, 0x81, 0x91, 0x91, 0x72}; return f[col]; }
        case 'H': { uint8_t f[] = {0xFF, 0x08, 0x08, 0x08, 0xFF}; return f[col]; }
        case 'I': { uint8_t f[] = {0x81, 0x81, 0xFF, 0x81, 0x81}; return f[col]; }
        case 'J': { uint8_t f[] = {0x60, 0x80, 0x81, 0x7F, 0x00}; return f[col]; }
        case 'K': { uint8_t f[] = {0xFF, 0x08, 0x14, 0x22, 0xC1}; return f[col]; }
        case 'L': { uint8_t f[] = {0xFF, 0x80, 0x80, 0x80, 0x80}; return f[col]; }
        case 'M': { uint8_t f[] = {0xFF, 0x02, 0x04, 0x02, 0xFF}; return f[col]; }
        case 'N': { uint8_t f[] = {0xFF, 0x06, 0x18, 0x60, 0xFF}; return f[col]; }
        case 'O': { uint8_t f[] = {0x7E, 0x81, 0x81, 0x81, 0x7E}; return f[col]; }
        case 'P': { uint8_t f[] = {0xFF, 0x11, 0x11, 0x11, 0x0E}; return f[col]; }
        case 'Q': { uint8_t f[] = {0x7E, 0x81, 0x85, 0x82, 0x7D}; return f[col]; }
        case 'R': { uint8_t f[] = {0xFF, 0x09, 0x19, 0x29, 0x46}; return f[col]; }
        case 'S': { uint8_t f[] = {0x46, 0x89, 0x89, 0x89, 0x72}; return f[col]; }
        case 'T': { uint8_t f[] = {0x01, 0x01, 0xFF, 0x01, 0x01}; return f[col]; }
        case 'U': { uint8_t f[] = {0x7F, 0x80, 0x80, 0x80, 0x7F}; return f[col]; }
        case 'V': { uint8_t f[] = {0x3F, 0x40, 0x80, 0x40, 0x3F}; return f[col]; }
        case 'W': { uint8_t f[] = {0x7F, 0x40, 0x38, 0x40, 0x7F}; return f[col]; }
        case 'X': { uint8_t f[] = {0xE3, 0x14, 0x08, 0x14, 0xE3}; return f[col]; }
        case 'Y': { uint8_t f[] = {0x03, 0x0C, 0xF0, 0x0C, 0x03}; return f[col]; }
        case 'Z': { uint8_t f[] = {0xC1, 0xA1, 0x91, 0x89, 0x87}; return f[col]; }
        case ':': { uint8_t f[] = {0x00, 0x00, 0x66, 0x00, 0x00}; return f[col]; }
        case ' ': default: return 0x00;
    }
}

// --- STATIC "GO" GENERATOR ---
constexpr MatrixFrame makeGoFrame() {
    uint8_t cols[12] = {0}; 
    cols[0] = 0x7E; cols[1] = 0x81; cols[2] = 0x91; cols[3] = 0x91; cols[4] = 0x72;
    cols[7] = 0x7E; cols[8] = 0x81; cols[9] = 0x81; cols[10] = 0x81; cols[11] = 0x7E;
    
    MatrixFrame frame = {0, 0, 0, 66}; 
    frame.data[0] = ((uint32_t)cols[0] << 24) | ((uint32_t)cols[1] << 16) | ((uint32_t)cols[2] << 8) | (uint32_t)cols[3];
    frame.data[1] = ((uint32_t)cols[4] << 24) | ((uint32_t)cols[5] << 16) | ((uint32_t)cols[6] << 8) | (uint32_t)cols[7];
    frame.data[2] = ((uint32_t)cols[8] << 24) | ((uint32_t)cols[9] << 16) | ((uint32_t)cols[10] << 8) | (uint32_t)cols[11];
    return frame;
}
constexpr MatrixFrame FRAME_GO = makeGoFrame();

// --- STANDARD TEMPERATURE FONT ---
constexpr uint8_t FONT_5x8[10][5] = {
    { 0xFF, 0x81, 0x81, 0x81, 0xFF }, { 0x80, 0x82, 0xFF, 0x80, 0x80 },
    { 0xC2, 0xA1, 0x91, 0x89, 0x86 }, { 0x42, 0x81, 0x89, 0x89, 0x76 },
    { 0x18, 0x14, 0x12, 0xFF, 0x10 }, { 0x4F, 0x89, 0x89, 0x89, 0x71 },
    { 0x7E, 0x89, 0x89, 0x89, 0x70 }, { 0x01, 0x01, 0x01, 0x01, 0xFF },
    { 0x76, 0x89, 0x89, 0x89, 0x76 }, { 0x0E, 0x11, 0x11, 0x11, 0xFF } 
};

constexpr MatrixFrame makeNumberFrame(int num) {
    uint8_t cols[12] = {0}; 
    if (num < 10) {
        cols[3] = FONT_5x8[num][0]; cols[4] = FONT_5x8[num][1]; cols[5] = FONT_5x8[num][2]; cols[6] = FONT_5x8[num][3]; cols[7] = FONT_5x8[num][4];
    } else {
        int d1 = num / 10; int d2 = num % 10;
        cols[0] = FONT_5x8[d1][0]; cols[1] = FONT_5x8[d1][1]; cols[2] = FONT_5x8[d1][2]; cols[3] = FONT_5x8[d1][3]; cols[4] = FONT_5x8[d1][4];
        cols[7] = FONT_5x8[d2][0]; cols[8] = FONT_5x8[d2][1]; cols[9] = FONT_5x8[d2][2]; cols[10] = FONT_5x8[d2][3]; cols[11] = FONT_5x8[d2][4];
    }
    MatrixFrame frame = {0, 0, 0, 66}; 
    frame.data[0] = ((uint32_t)cols[0] << 24) | ((uint32_t)cols[1] << 16) | ((uint32_t)cols[2] << 8) | (uint32_t)cols[3];
    frame.data[1] = ((uint32_t)cols[4] << 24) | ((uint32_t)cols[5] << 16) | ((uint32_t)cols[6] << 8) | (uint32_t)cols[7];
    frame.data[2] = ((uint32_t)cols[8] << 24) | ((uint32_t)cols[9] << 16) | ((uint32_t)cols[10] << 8) | (uint32_t)cols[11];
    return frame;
}

#define GEN_FRAME(n) { makeNumberFrame(n).data[0], makeNumberFrame(n).data[1], makeNumberFrame(n).data[2], makeNumberFrame(n).data[3] }

constexpr uint32_t NUMBERS_0_TO_50[51][4] = {
    GEN_FRAME(0),  GEN_FRAME(1),  GEN_FRAME(2),  GEN_FRAME(3),  GEN_FRAME(4),  GEN_FRAME(5),  GEN_FRAME(6),  GEN_FRAME(7),  GEN_FRAME(8),  GEN_FRAME(9),
    GEN_FRAME(10), GEN_FRAME(11), GEN_FRAME(12), GEN_FRAME(13), GEN_FRAME(14), GEN_FRAME(15), GEN_FRAME(16), GEN_FRAME(17), GEN_FRAME(18), GEN_FRAME(19),
    GEN_FRAME(20), GEN_FRAME(21), GEN_FRAME(22), GEN_FRAME(23), GEN_FRAME(24), GEN_FRAME(25), GEN_FRAME(26), GEN_FRAME(27), GEN_FRAME(28), GEN_FRAME(29),
    GEN_FRAME(30), GEN_FRAME(31), GEN_FRAME(32), GEN_FRAME(33), GEN_FRAME(34), GEN_FRAME(35), GEN_FRAME(36), GEN_FRAME(37), GEN_FRAME(38), GEN_FRAME(39),
    GEN_FRAME(40), GEN_FRAME(41), GEN_FRAME(42), GEN_FRAME(43), GEN_FRAME(44), GEN_FRAME(45), GEN_FRAME(46), GEN_FRAME(47), GEN_FRAME(48), GEN_FRAME(49), GEN_FRAME(50)
};

#include "christmas_messages.h"   // uses getCharCol() above

xmas::Note carolNext = {0, 0};   // read ahead: how long a note rings depends on the next one

ModulinoLEDMatrix matrix_1;
ModulinoLEDMatrix matrix_2(0x40);
ModulinoLEDMatrix matrix_3(0x41);
ModulinoThermo thermo;
ModulinoLight light;
ModulinoButtons buttons;
ModulinoVibro vibro;
ModulinoBuzzer buzzer;

float celsius = 0;
int matrix2_mode = 0; // 0 = Arduino logo, 3 = Christmas messages (all matrices), 4 = Christmas animations (all matrices)

// Physical left-to-right order of the matrices for the wide scroll
ModulinoLEDMatrix* const WIDE_PANELS[3] = { &matrix_1, &matrix_2, &matrix_3 };

// Sends a 36-column canvas to the 3 matrices, left to right
void showCanvas(const xmas::Canvas& c) {
  for (int p = 0; p < 3; p++) {
    uint8_t m[12];
    memcpy(m, c.col + p * 12, 12);
    // The matrix takes a frame that begins with one of these words as a command: "CF"
    // rewrites its I2C address and "DIE" jumps to the bootloader. Drop one pixel then.
    if (!memcmp(m, "CF", 2) || !memcmp(m, "DIE", 3) || !memcmp(m, "MON", 3) || !memcmp(m, "GS4", 3)) m[1] &= m[1] - 1;
    uint32_t frame[4];
    frame[0] = ((uint32_t)m[0] << 24) | ((uint32_t)m[1] << 16) | ((uint32_t)m[2] << 8) | m[3];
    frame[1] = ((uint32_t)m[4] << 24) | ((uint32_t)m[5] << 16) | ((uint32_t)m[6] << 8) | m[7];
    frame[2] = ((uint32_t)m[8] << 24) | ((uint32_t)m[9] << 16) | ((uint32_t)m[10] << 8) | m[11];
    frame[3] = 66;
    WIDE_PANELS[p]->setFrame(frame);
  }
}

// --- CHRISTMAS MESSAGES ---
static_assert(xmas::MESSAGE_COUNT > 1 && xmas::MESSAGE_COUNT <= 32, "messagesShown holds up to 32 messages");

// Picks the next message at random. All of them show once before any repeats
void nextMessage() {
  if (messagesShown == 0xFFFFFFFFu >> (32 - xmas::MESSAGE_COUNT)) messagesShown = 0;
  int previous = messageIndex;
  do { messageIndex = random(xmas::MESSAGE_COUNT); } while (messageIndex == previous || (messagesShown >> messageIndex & 1));
  messagesShown |= 1UL << messageIndex;
  messageStep = 0;
  messageWaiting = false;
}

void messagesUpdate() {
  xmas::Canvas c(xmas::WIDE_W);
  if (messageWaiting) {
    // A few stars blink meanwhile, so the hat does not look switched off
    unsigned long waited = millis() - messageWaitStart;
    if (waited < messageWait) {
      for (int p = 0; p < 3; p++) xmas::tileOn(c, p, xmas::night, waited / xmas::ANIM_FRAME_MS, messageIndex * 3 + p);
      showCanvas(c);
      return;
    }
    nextMessage();
  }
  bool visible = xmas::drawMessage(c, xmas::MESSAGES[messageIndex], messageStep++);
  showCanvas(c);
  if (!visible) {
    messageWaiting = true;
    messageWaitStart = millis();
    messageWait = random(MESSAGE_WAIT_MIN_MS, MESSAGE_WAIT_MAX_MS + 1);
  }
}

// --- CHRISTMAS ANIMATIONS ---
// Picks the next show at random: a scene that travels across the 3 matrices, or three
// different tiles, one on each matrix
void nextShow() {
  showFrame = 0;
  showSeed = random(65536);
  int previous = showScene;
  if (random(2)) {
    do { showScene = random(xmas::SCENE_COUNT); } while (showScene == previous);
    return;
  }
  showScene = -1;
  showTiles[0] = random(xmas::TILE_COUNT);
  do { showTiles[1] = random(xmas::TILE_COUNT); } while (showTiles[1] == showTiles[0]);
  do { showTiles[2] = random(xmas::TILE_COUNT); } while (showTiles[2] == showTiles[0] || showTiles[2] == showTiles[1]);
}

// Called every ANIM_FRAME_MS while in animations mode
void animationsUpdate() {
  int length = showScene < 0 ? xmas::TILE_FRAMES : xmas::SCENES[showScene].frames;
  if (showFrame >= length) nextShow();

  xmas::Canvas c(xmas::WIDE_W);
  if (showScene >= 0) {
    xmas::SCENES[showScene].draw(c, showFrame, showSeed);
  } else {
    for (int p = 0; p < 3; p++) xmas::tileOn(c, p, xmas::TILES[showTiles[p]], showFrame, showSeed + p);
  }
  showCanvas(c);
  showFrame++;
}

void startAnimations() {
  randomSeed(micros());
  matrix2_mode = 4;
  nextShow();
  lastAnimTime = millis() - xmas::ANIM_FRAME_MS;   // draw the first frame right away
}

// --- CAROL PLAYER ---
void sendNote(uint16_t freq, unsigned long ms) {
  delayMicroseconds(BUS_QUIET_US);
  buzzer.tone(freq, ms);
  delayMicroseconds(BUS_QUIET_US);
}

// Plays one of the carols, a different one from the last
void startCarol() {
  int previous = carolIndex;
  do { carolIndex = random(xmas::CAROL_COUNT); } while (carolIndex == previous);
  carolPos = xmas::CAROLS[carolIndex].melody;
  carolHasNext = xmas::readNote(carolPos, xmas::CAROLS[carolIndex].bpm, carolNext);
  soundFreq = 0;
  nextNoteAt = millis();
  carolPlaying = true;
}

void stopCarol() {
  if (!carolPlaying) return;
  carolPlaying = false;
  soundFreq = 0;
  buzzer.noTone();
}

// Starts the next note when it is time, and keeps sending the one that sounds: while the
// matrices are being drawn the buzzer sometimes goes quiet in the middle of a note, and
// sending the note again makes it sound at once.
void updateCarol() {
  if (!carolPlaying) return;
  unsigned long now = millis();

  if ((long)(now - nextNoteAt) >= 0) {
    if (!carolHasNext) { stopCarol(); return; }
    unsigned long ms = carolNext.ms;
    soundFreq = carolNext.freq;
    carolHasNext = xmas::readNote(carolPos, xmas::CAROLS[carolIndex].bpm, carolNext);
    uint16_t next = carolHasNext ? carolNext.freq : 0;
    unsigned long length = ms;
    if (next && next == soundFreq) length = ms - min((unsigned long)REPEAT_GAP_MS, ms / 4);
    else if (next)                 length = ms + OVERLAP_MS;
    soundSent = now;
    soundEnd = nextNoteAt + length;
    nextNoteAt += ms;   // from the planned time, so delays never add up
    if (soundFreq && (long)(soundEnd - now) > 0) sendNote(soundFreq, soundEnd - now);
    return;
  }

  if (!soundFreq || now - soundSent < NOTE_REFRESH_MS || (long)(soundEnd - now) < 5) return;
  soundSent = now;
  sendNote(soundFreq, soundEnd - now);
}

// --- BUTTONS ---
// A change counts once two readings in a row agree, so a bad reading while the bus is
// busy never looks like a press or a release
void pollButtons() {
  if (millis() - lastButtonPoll < BUTTON_POLL_MS) return;
  lastButtonPoll = millis();
  buttons.update();
  for (int i = 0; i < 3; i++) {
    bool raw = buttons.isPressed(i);
    if (raw == rawState[i]) buttonState[i] = raw;
    rawState[i] = raw;
  }
}

void updateVibration() {
  if (pendingVibrations <= 0 && !vibroState) return;
  unsigned long now = millis();
  if (vibroState) {
    if (now - lastVibroToggleTime >= VIBRO_ON_MS) {
      vibro.off();
      vibroState = false;
      lastVibroToggleTime = now;
      pendingVibrations--;
    }
  } else {
    if (pendingVibrations > 0 && (now - lastVibroToggleTime >= VIBRO_OFF_MS)) {
      vibro.on(255); 
      vibroState = true;
      lastVibroToggleTime = now;
    }
  }
}

void setup() {
  Modulino.begin();
  Wire.setClock(400000); 

  thermo.begin();
  matrix_1.begin();
  matrix_2.begin();
  matrix_3.begin();
  light.begin();
  buttons.begin();
  vibro.begin();
  buzzer.begin();

  matrix_1.clear();
  matrix_2.clear();
  matrix_3.clear();

  matrix2_mode = 0;
  matrix_2.setFrame(LEDMATRIX_ARDUINO_LOOP);
  lastThermoTime = millis();

  pendingVibrations = STARTUP_VIBRATIONS;   // "I'm awake" buzz
}

void loop() {
  updateVibration();
  updateCarol();

  // --- BUTTON CONTROL LOGIC ---
  pollButtons();

  // Button A (Arduino Logo) Edge Detection
  bool stateA = buttonState[0];
  if (stateA && !lastStateA) {
    stopCarol();
    pendingVibrations = 1;
    buzzer.tone(BEEP_A_HZ, BEEP_MS);
    if (matrix2_mode >= 3) { lastThermoTime = 0; matrix_1.clear(); } // Restore temperature on matrix 1 right away
    matrix2_mode = 0;
    matrix_2.setFrame(LEDMATRIX_ARDUINO_LOOP);
  }
  lastStateA = stateA;

  // Button B (Christmas Messages) Edge Detection
  bool stateB = buttonState[1];
  if (stateB && !lastStateB) {
    // Messages scroll across the 3 matrices, in random order and with a random wait
    // in between. Press again to bring the next one right away
    stopCarol();
    pendingVibrations = 2;
    buzzer.tone(BEEP_B_HZ, BEEP_MS);
    randomSeed(micros());
    nextMessage();
    matrix2_mode = 3;
    matrix_1.clear();
    matrix_2.clear();
    matrix_3.clear();
  }
  lastStateB = stateB;

  // Button C (Christmas Animations) Hold & Edge Detection
  bool stateC = buttonState[2];
  if (stateC && !lastStateC) {
    btnCPressStart = millis();
    btnCHandledLong = false;
  }
  if (stateC && !btnCHandledLong && millis() - btnCPressStart >= LONG_PRESS_MS) {
    // Long press: animations with a random carol
    btnCHandledLong = true;
    pendingVibrations = 3;
    stopCarol();
    startAnimations();
    startCarol();
  }
  if (!stateC && lastStateC && !btnCHandledLong) {
    // Short press: animations without music. Press again for another one
    stopCarol();
    pendingVibrations = 3;
    buzzer.tone(BEEP_C_HZ, BEEP_MS);
    startAnimations();
  }
  lastStateC = stateC;

  // --- OVERRIDE TIER 1: GLOBAL COUNTDOWN (Available State Machine) ---
  if (isCountdownActive) {
    unsigned long elapsed = millis() - countdownStartTime;
    
    if (elapsed < 3000) {
      int currentSecond = 3 - (elapsed / 1000); 
      
      if (currentSecond != lastCountdownSecond) {
        lastCountdownSecond = currentSecond;
        
        matrix_1.setFrame(NUMBERS_0_TO_50[currentSecond]);
        matrix_2.setFrame(NUMBERS_0_TO_50[currentSecond]);
        matrix_3.clear(); 
        matrix_3.setFrame(NUMBERS_0_TO_50[currentSecond]);

        vibro.on(255);
        vibroState = true;
        lastVibroToggleTime = millis();
        pendingVibrations = 0; 
        
        buzzer.tone(1047, 150); 
      }
    } else {
      isCountdownActive = false;
      isGoBlinkingActive = true;
      goBlinkStartTime = millis();
      goIsCurrentlyOn = false; 
      buzzer.tone(2093, 1500); 
    }
  } 
  
  // --- OVERRIDE TIER 2: "GO" BLINKING ---
  else if (isGoBlinkingActive) {
    unsigned long elapsed = millis() - goBlinkStartTime;
    
    if (elapsed < 1500) {
      bool shouldBeOn = (elapsed % 500) < 300; 
      
      if (shouldBeOn != goIsCurrentlyOn) {
        goIsCurrentlyOn = shouldBeOn;
        
        if (shouldBeOn) {
          matrix_1.setFrame(FRAME_GO.data);
          matrix_2.setFrame(FRAME_GO.data);
          matrix_3.clear();
          matrix_3.setFrame(FRAME_GO.data);
          
          vibro.on(255);
          vibroState = true;
          lastVibroToggleTime = millis();
          pendingVibrations = 0; 
          
        } else {
          matrix_1.clear();
          matrix_2.clear();
          matrix_3.clear();
        }
      }
    } else {
      isGoBlinkingActive = false;
      int tempIdx = int(celsius);
      if (tempIdx >= 0 && tempIdx <= 50) {
        matrix_1.setFrame(NUMBERS_0_TO_50[tempIdx]);
      }
      matrix_3.clear(); 
    }
  }
  
  // --- NORMAL ANIMATION TIERS ---
  else {
    
    // --- TIER 1: FAST TIMER (Christmas Messages & Animations) ---
    if (matrix2_mode == 3 && millis() - lastScrollTime >= (unsigned long)scrollSpeed) {
      lastScrollTime = millis();
      messagesUpdate();
    }
    if (matrix2_mode == 4 && millis() - lastAnimTime >= xmas::ANIM_FRAME_MS) {
      lastAnimTime = millis();
      animationsUpdate();
    }

    // --- TIER 2: MEDIUM TIMER (IR Sensor & Heatwave) ---
    if (matrix2_mode < 3 && millis() - lastHeatwaveTime >= 40) {
      lastHeatwaveTime = millis(); 
      light.update();
      int ir = light.getIR();
      int sensorValue = ir; 
      if (sensorValue > 1023) sensorValue = 1023;
      if (sensorValue < 0) sensorValue = 0;
      float baseHeight = sensorValue * (6.0 / 1023.0);

      matrix_3.clear();
      matrix_3.beginDraw();
      matrix_3.stroke(0xFFFFFF); 
      for (int x = 0; x < 12; x++) {
        float mountainHeight = sin(x * (3.14159 / 11.0)) * 2.0; 
        int totalHeight = round(baseHeight + mountainHeight);
        if (totalHeight > 8) totalHeight = 8;
        if (totalHeight < 0) totalHeight = 0;
        if (totalHeight > 0) {
          int startY = 8 - totalHeight;
          matrix_3.line(x, startY, x, 7);
        }
      }
      matrix_3.endDraw(); 
    }
  }

  // --- TIER 3: SLOW TIMER (Thermometer) ---
  // Not while the messages or animations run: reading it would hold up the music
  if (matrix2_mode < 3 && millis() - lastThermoTime >= 2000) {
    lastThermoTime = millis(); 
    celsius = thermo.getTemperature();
    if (!isCountdownActive && !isGoBlinkingActive) {
      int tempIdx = int(celsius);
      if (tempIdx >= 0 && tempIdx <= 50) {
        matrix_1.setFrame(NUMBERS_0_TO_50[tempIdx]);
      }
    }
  }
}