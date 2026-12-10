/**
 * Modulino LED Matrix + Sensors + Animated Makey + Maker Faire Shenzhen 2026 + Buzzer
 */
#include "ArduinoGraphics.h"
#include <Arduino_Modulino.h>
#include "Modulino_LED_Matrix.h"
#include "LEDMatrixGallery.h"
#include "matrix_collection.h"
#include <math.h>

// --- TASK SCHEDULING TIMERS ---
unsigned long lastScrollTime = 0;
unsigned long lastHeatwaveTime = 0;
unsigned long lastThermoTime = 0;

int scrollSpeed = 70; 

// --- BUTTON STATE TRACKING ---
bool lastStateB = false;
bool lastStateA = false;
bool lastStateC = false;

// --- GREETING SCROLL (Button B) STATE ---
int junctionScrollCol = 0;
int greetingMsg = 0;          // which message is scrolling (0 or 1), they alternate

// --- MAKEY ANIMATION (Button C) STATE ---
enum MakeyAction : uint8_t { MK_IDLE, MK_BLINK, MK_WAVE, MK_WALK, MK_CHEER };
MakeyAction makeyAction = MK_IDLE;
int makeyX = 12;                       // left column of Makey on the 36-column canvas (0, 12 or 24 at rest)
int makeyTargetX = 12;                 // where a walk ends
int makeyTick = 0;                     // fast-timer ticks into the current action
unsigned long makeyNextActionTime = 0; // when the next random action starts
int sideScroll = -1;                   // side matrices: -1 = showing 你好, otherwise scroll column of 深圳制汇节
unsigned long sideNextScrollTime = 0;  // when 深圳制汇节 next scrolls through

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

// --- GREETING WIDE SCROLL (spans the 3 matrices = 36 columns) ---
// Two messages take turns, one full pass each:
//   0: "来打个招呼！"            (Come to say Hi!)
//   1: "ARDUINO ♥ 深圳制汇节"   (Arduino loves Maker Faire Shenzhen)
// Chinese characters are hand-drawn 8x8 glyphs.
// Each byte is one column (left to right), bit 0 = top row; 0x00 = spacing.
constexpr uint8_t MESSAGE_COLS[] = {
    0x48, 0x2E, 0x1A, 0xFF, 0x1A, 0x2E, 0x48, 0x00,  // 来
    0x92, 0xFF, 0x0A, 0x00, 0x02, 0x82, 0xFE, 0x02, 0x00,  // 打
    0x08, 0x04, 0x02, 0xF9, 0x02, 0x04, 0x08, 0x00,  // 个
    0x92, 0xFF, 0x0A, 0x00, 0xF5, 0x93, 0x99, 0xFF, 0x00,  // 招
    0x1E, 0x12, 0x1E, 0x00, 0x06, 0x85, 0xFD, 0x07, 0x00,  // 呼
    0x5F, 0x00,  // ！
};
constexpr int MESSAGE_LEN = sizeof(MESSAGE_COLS);

// "深圳制汇节" (Maker Faire Shenzhen): used by the Button B scroll and by Makey's side matrices
constexpr uint8_t SHENZHEN_COLS[] = {
    0x89, 0x52, 0x00, 0x53, 0x35, 0xFB, 0x35, 0x53, 0x00,  // 深
    0x88, 0xFE, 0x88, 0x40, 0x3F, 0x00, 0x7E, 0x00, 0xFF, 0x00,  // 圳
    0x7B, 0x0A, 0xFF, 0x4A, 0x7A, 0x00, 0x3E, 0x80, 0xFF, 0x00,  // 制
    0x89, 0x52, 0x00, 0xFF, 0x81, 0x81, 0x81, 0x81, 0x00,  // 汇
    0x12, 0x12, 0x17, 0xF2, 0x12, 0x57, 0x72, 0x02, 0x00,  // 节
};
constexpr int SHENZHEN_LEN = sizeof(SHENZHEN_COLS);
// Heart ("loves")
//   .......
//   .XX.XX.
//   XXXXXXX
//   XXXXXXX
//   .XXXXX.
//   ..XXX..
//   ...X...
//   .......
constexpr uint8_t GLYPH_HEART[7] = { 0x0C, 0x1E, 0x3E, 0x7C, 0x3E, 0x1E, 0x0C };
constexpr int HEART_W = sizeof(GLYPH_HEART);

constexpr char LOVES_WORD[] = "ARDUINO";              // drawn with the 5x8 Latin font
constexpr int LOVES_WORD_COLS = (sizeof(LOVES_WORD) - 1) * 6;
constexpr int LOVES_GAP = 3;                          // space between words
constexpr int LOVES_LEN = LOVES_WORD_COLS + LOVES_GAP + HEART_W + LOVES_GAP + SHENZHEN_LEN;

constexpr int WIDE_COLS = 36;

// Column `textCol` of message 1
constexpr uint8_t getLovesColumn(int textCol) {
    if (textCol < LOVES_WORD_COLS) return getCharCol(LOVES_WORD[textCol / 6], textCol % 6);
    textCol -= LOVES_WORD_COLS + LOVES_GAP;
    if (textCol < 0) return 0x00;
    if (textCol < HEART_W) return GLYPH_HEART[textCol];
    textCol -= HEART_W + LOVES_GAP;
    if (textCol < 0 || textCol >= SHENZHEN_LEN) return 0x00;
    return SHENZHEN_COLS[textCol];
}

constexpr int greetingLen(int msg) { return msg == 0 ? MESSAGE_LEN : LOVES_LEN; }

// Frames for one full pass: text enters from the right and leaves on the left
constexpr int greetingFrames(int msg) { return WIDE_COLS + greetingLen(msg) + 1; }

constexpr uint8_t getJunctionColumn(int msg, int colIndex) {
    if (colIndex < WIDE_COLS) return 0x00;
    int textCol = colIndex - WIDE_COLS;
    if (textCol >= greetingLen(msg)) return 0x00;
    return msg == 0 ? MESSAGE_COLS[textCol] : getLovesColumn(textCol);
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

// --- MAKEY, the Maker Faire robot (Button C) ---
// Each byte is one column (left to right), bit 0 = top row.
// MAKEY_WITH_M: 1 = body drawn as an "M" under the shoulder bar, 0 = solid body.
#define MAKEY_WITH_M 1

#if MAKEY_WITH_M

// Standing
//   ....XXXX....
//   ...X.XX.X...
//   .XXXXXXXXXX.
//   .X.XX..XX.X.
//   .X.X.XX.X.X.
//   .X.X....X.X.
//   ....X..X....
//   ...XX..XX...
constexpr uint8_t MAKEY_STAND[12] = { 0x00, 0x3C, 0x04, 0xBE, 0xCD, 0x17, 0x17, 0xCD, 0xBE, 0x04, 0x3C, 0x00 };

// Blinking
//   ....XXXX....
//   ...XXXXXX...
//   .XXXXXXXXXX.
//   .X.XX..XX.X.
//   .X.X.XX.X.X.
//   .X.X....X.X.
//   ....X..X....
//   ...XX..XX...
constexpr uint8_t MAKEY_BLINK[12] = { 0x00, 0x3C, 0x04, 0xBE, 0xCF, 0x17, 0x17, 0xCF, 0xBE, 0x04, 0x3C, 0x00 };

// Walking stride (alternates with standing)
//   ....XXXX....
//   ...X.XX.X...
//   .XXXXXXXXXX.
//   .X.XX..XX.X.
//   .X.X.XX.X.X.
//   .X.X....X.X.
//   ...X....X...
//   ..XX....XX..
constexpr uint8_t MAKEY_STRIDE[12] = { 0x00, 0x3C, 0x84, 0xFE, 0x0D, 0x17, 0x17, 0x0D, 0xFE, 0x84, 0x3C, 0x00 };

// Waving, arm up
//   ....XXXX..X.
//   ...X.XX.X.X.
//   .XXXXXXXXXX.
//   .X.XX..XX...
//   .X.X.XX.X...
//   .X.X....X...
//   ....X..X....
//   ...XX..XX...
constexpr uint8_t MAKEY_WAVE_A[12] = { 0x00, 0x3C, 0x04, 0xBE, 0xCD, 0x17, 0x17, 0xCD, 0xBE, 0x04, 0x07, 0x00 };

// Waving, arm out
//   ....XXXX...X
//   ...X.XX.X.X.
//   .XXXXXXXXXX.
//   .X.XX..XX...
//   .X.X.XX.X...
//   .X.X....X...
//   ....X..X....
//   ...XX..XX...
constexpr uint8_t MAKEY_WAVE_B[12] = { 0x00, 0x3C, 0x04, 0xBE, 0xCD, 0x17, 0x17, 0xCD, 0xBE, 0x04, 0x06, 0x01 };

// Cheering, both arms up
//   .X..XXXX..X.
//   .X.X.XX.X.X.
//   .XXXXXXXXXX.
//   ...XX..XX...
//   ...X.XX.X...
//   ...X....X...
//   ....X..X....
//   ...XX..XX...
constexpr uint8_t MAKEY_CHEER[12] = { 0x00, 0x07, 0x04, 0xBE, 0xCD, 0x17, 0x17, 0xCD, 0xBE, 0x04, 0x07, 0x00 };

#else

// Standing
//   ....XXXX....
//   ...X.XX.X...
//   .XXXXXXXXXX.
//   .X.XX..XX.X.
//   .X.XXXXXX.X.
//   .X.XXXXXX.X.
//   ....X..X....
//   ...XX..XX...
constexpr uint8_t MAKEY_STAND[12] = { 0x00, 0x3C, 0x04, 0xBE, 0xFD, 0x37, 0x37, 0xFD, 0xBE, 0x04, 0x3C, 0x00 };

// Blinking
//   ....XXXX....
//   ...XXXXXX...
//   .XXXXXXXXXX.
//   .X.XX..XX.X.
//   .X.XXXXXX.X.
//   .X.XXXXXX.X.
//   ....X..X....
//   ...XX..XX...
constexpr uint8_t MAKEY_BLINK[12] = { 0x00, 0x3C, 0x04, 0xBE, 0xFF, 0x37, 0x37, 0xFF, 0xBE, 0x04, 0x3C, 0x00 };

// Walking stride (alternates with standing)
//   ....XXXX....
//   ...X.XX.X...
//   .XXXXXXXXXX.
//   .X.XX..XX.X.
//   .X.XXXXXX.X.
//   .X.XXXXXX.X.
//   ...X....X...
//   ..XX....XX..
constexpr uint8_t MAKEY_STRIDE[12] = { 0x00, 0x3C, 0x84, 0xFE, 0x3D, 0x37, 0x37, 0x3D, 0xFE, 0x84, 0x3C, 0x00 };

// Waving, arm up
//   ....XXXX..X.
//   ...X.XX.X.X.
//   .XXXXXXXXXX.
//   .X.XX..XX...
//   .X.XXXXXX...
//   .X.XXXXXX...
//   ....X..X....
//   ...XX..XX...
constexpr uint8_t MAKEY_WAVE_A[12] = { 0x00, 0x3C, 0x04, 0xBE, 0xFD, 0x37, 0x37, 0xFD, 0xBE, 0x04, 0x07, 0x00 };

// Waving, arm out
//   ....XXXX...X
//   ...X.XX.X.X.
//   .XXXXXXXXXX.
//   .X.XX..XX...
//   .X.XXXXXX...
//   .X.XXXXXX...
//   ....X..X....
//   ...XX..XX...
constexpr uint8_t MAKEY_WAVE_B[12] = { 0x00, 0x3C, 0x04, 0xBE, 0xFD, 0x37, 0x37, 0xFD, 0xBE, 0x04, 0x06, 0x01 };

// Cheering, both arms up
//   .X..XXXX..X.
//   .X.X.XX.X.X.
//   .XXXXXXXXXX.
//   ...XX..XX...
//   ...XXXXXX...
//   ...XXXXXX...
//   ....X..X....
//   ...XX..XX...
constexpr uint8_t MAKEY_CHEER[12] = { 0x00, 0x07, 0x04, 0xBE, 0xFD, 0x37, 0x37, 0xFD, 0xBE, 0x04, 0x07, 0x00 };

#endif

// "你好" (Hello) shown on the two matrices Makey is not on
// 你 (ni)
//   ..X..X...
//   .X..X....
//   XX.XXXXXX
//   .X.X....X
//   .X...X...
//   .X.X.X.X.
//   .X.X.X.X.
//   .X..XX...
constexpr uint8_t GLYPH_NI[9] = { 0x04, 0xFE, 0x01, 0x6C, 0x86, 0xF5, 0x04, 0x64, 0x0C };

// 好 (hao)
//   .X.......
//   .X...XXXX
//   XXXX...X.
//   X..X..X..
//   X.X..XXXX
//   .X....X..
//   .XX...X..
//   X..X.XX..
constexpr uint8_t GLYPH_HAO[9] = { 0x9C, 0x67, 0x54, 0x8C, 0x00, 0x92, 0xFA, 0x16, 0x12 };

constexpr unsigned long SIDE_HELLO_MS = 6000;   // how long 你好 shows between Shenzhen scrolls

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

ModulinoLEDMatrix matrix_1;
ModulinoLEDMatrix matrix_2(0x40);
ModulinoLEDMatrix matrix_3(0x41);
ModulinoThermo thermo;
ModulinoLight light;
ModulinoButtons buttons;
ModulinoVibro vibro;
ModulinoBuzzer buzzer;

float celsius = 0;
int matrix2_mode = 0; // 0 = Arduino logo, 3 = Greeting scroll (all matrices), 4 = Makey (all matrices)

// Physical left-to-right order of the matrices for the wide scroll
ModulinoLEDMatrix* const WIDE_PANELS[3] = { &matrix_1, &matrix_2, &matrix_3 };

// Sends a 36-column canvas to the 3 matrices, left to right
void showCanvas(const uint8_t* c) {
  for (int p = 0; p < 3; p++) {
    const uint8_t* m = c + p * 12;
    uint32_t frame[4];
    frame[0] = ((uint32_t)m[0] << 24) | ((uint32_t)m[1] << 16) | ((uint32_t)m[2] << 8) | m[3];
    frame[1] = ((uint32_t)m[4] << 24) | ((uint32_t)m[5] << 16) | ((uint32_t)m[6] << 8) | m[7];
    frame[2] = ((uint32_t)m[8] << 24) | ((uint32_t)m[9] << 16) | ((uint32_t)m[10] << 8) | m[11];
    frame[3] = 66;
    WIDE_PANELS[p]->setFrame(frame);
  }
}

void showJunctionFrame(int offset) {
  uint8_t c[36];
  for (int i = 0; i < 36; i++) { c[i] = getJunctionColumn(greetingMsg, offset + i); }
  showCanvas(c);
}

// --- MAKEY ANIMATION ---
const uint8_t* makeySprite = MAKEY_STAND;   // Makey's current pose

// Draws Makey at makeyX. The other two matrices show 你好, or 深圳制汇节 scrolling
// through them (left to right, skipping Makey); they stay dark while Makey walks.
void drawMakeyScene() {
  uint8_t c[36] = {0};
  if (makeyAction != MK_WALK) {
    int makeyPanel = makeyX / 12;
    int side[2], n = 0;
    for (int p = 0; p < 3; p++) if (p != makeyPanel) side[n++] = p;
    if (sideScroll < 0) {
      for (int i = 0; i < 9; i++) {
        c[side[0] * 12 + 1 + i] = GLYPH_NI[i];
        c[side[1] * 12 + 1 + i] = GLYPH_HAO[i];
      }
    } else {
      for (int v = 0; v < 24; v++) {
        int t = sideScroll + v - 24;   // text enters from the right
        c[side[v / 12] * 12 + v % 12] = (t >= 0 && t < SHENZHEN_LEN) ? SHENZHEN_COLS[t] : 0x00;
      }
    }
  }
  for (int i = 0; i < 12; i++) {
    int col = makeyX + i;
    if (col >= 0 && col < 36) c[col] |= makeySprite[i];
  }
  showCanvas(c);
}

// Back to standing still, and pick when the next action starts
void makeyFinish() {
  makeyAction = MK_IDLE;
  makeySprite = MAKEY_STAND;
  makeyNextActionTime = millis() + random(2500, 6000);
}

void makeyStartAction() {
  makeyTick = 0;
  long r = random(100);
  if (r < 30)      makeyAction = MK_BLINK;
  else if (r < 60) makeyAction = MK_WAVE;
  else if (r < 90 && sideScroll < 0) {
    // Walk to one of the other two matrices (not while 深圳制汇节 is scrolling)
    makeyAction = MK_WALK;
    int panel = makeyX / 12;
    makeyTargetX = ((panel + 1 + random(2)) % 3) * 12;
  }
  else             makeyAction = MK_CHEER;
}

// Starts Makey standing on the middle matrix
void makeyBegin() {
  makeyX = 12;
  makeyAction = MK_IDLE;
  makeySprite = MAKEY_STAND;
  makeyNextActionTime = millis() + 2000;
  sideScroll = -1;
  sideNextScrollTime = millis() + SIDE_HELLO_MS;
  drawMakeyScene();
}

// Called on every fast-timer tick (scrollSpeed ms) while in Makey mode
void makeyUpdate() {
  makeyTick++;
  switch (makeyAction) {
    case MK_IDLE:
      if ((long)(millis() - makeyNextActionTime) >= 0) makeyStartAction();
      break;
    case MK_BLINK:
      makeySprite = MAKEY_BLINK;
      if (makeyTick >= 3) makeyFinish();
      break;
    case MK_WAVE:
      makeySprite = ((makeyTick / 4) % 2) ? MAKEY_WAVE_B : MAKEY_WAVE_A;
      if (makeyTick >= 25) makeyFinish();
      break;
    case MK_CHEER:
      makeySprite = ((makeyTick / 5) % 2) ? MAKEY_STAND : MAKEY_CHEER;
      if (makeyTick >= 30) makeyFinish();
      break;
    case MK_WALK:
      if (makeyTick % 2 == 0) makeyX += (makeyTargetX > makeyX) ? 1 : -1;   // one column every 2 ticks
      makeySprite = ((makeyX / 3) % 2) ? MAKEY_STRIDE : MAKEY_STAND;
      if (makeyX == makeyTargetX) {
        makeyFinish();
        sideNextScrollTime = millis() + SIDE_HELLO_MS;   // say 你好 first on arrival
      }
      break;
  }

  // Side matrices: 你好 for a while, then one pass of 深圳制汇节
  if (sideScroll < 0) {
    if ((long)(millis() - sideNextScrollTime) >= 0 && makeyAction != MK_WALK) sideScroll = 0;
  } else if (++sideScroll > 24 + SHENZHEN_LEN) {
    sideScroll = -1;
    sideNextScrollTime = millis() + SIDE_HELLO_MS;
  }

  drawMakeyScene();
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

  // --- BUTTON CONTROL LOGIC ---
  buttons.update();

  // Button A (Arduino Logo) Edge Detection
  bool stateA = buttons.isPressed(0);
  if (stateA && !lastStateA) {
    pendingVibrations = 1;
    buzzer.tone(BEEP_A_HZ, BEEP_MS);
    if (matrix2_mode >= 3) { lastThermoTime = 0; matrix_1.clear(); } // Restore temperature on matrix 1 right away
    matrix2_mode = 0;
    matrix_2.setFrame(LEDMATRIX_ARDUINO_LOOP);
  }
  lastStateA = stateA;

  // Button B (Greeting Scroll) Edge Detection
  bool stateB = buttons.isPressed(1);
  if (stateB && !lastStateB) {
    // Wide scroll across the 3 matrices: "来打个招呼！", then "ARDUINO ♥ 深圳制汇节", and so on
    pendingVibrations = 2;
    buzzer.tone(BEEP_B_HZ, BEEP_MS);
    matrix2_mode = 3;
    junctionScrollCol = 0;
    greetingMsg = 0;
    matrix_1.clear();
    matrix_2.clear();
    matrix_3.clear();
  }
  lastStateB = stateB;

  // Button C (Makey) Edge Detection
  bool stateC = buttons.isPressed(2);
  if (stateC && !lastStateC) {
    // Makey lives on all 3 matrices: blinks, waves, cheers and walks around,
    // with 你好 / 深圳制汇节 on the matrices it is not standing on
    pendingVibrations = 3;
    buzzer.tone(BEEP_C_HZ, BEEP_MS);
    randomSeed(micros());
    matrix2_mode = 4;
    makeyBegin();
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
    
    // --- TIER 1: FAST TIMER (Greeting Wide Scroll + Makey Animation) ---
    if (millis() - lastScrollTime >= scrollSpeed) {
      lastScrollTime = millis();

      if (matrix2_mode == 3) {
        showJunctionFrame(junctionScrollCol);
        junctionScrollCol++;
        if (junctionScrollCol >= greetingFrames(greetingMsg)) {
          junctionScrollCol = 0;
          greetingMsg = 1 - greetingMsg;   // next pass shows the other message
        }
      }

      if (matrix2_mode == 4) makeyUpdate();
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
  if (millis() - lastThermoTime >= 2000) {
    lastThermoTime = millis(); 
    celsius = thermo.getTemperature();
    if (!isCountdownActive && !isGoBlinkingActive && matrix2_mode < 3) {
      int tempIdx = int(celsius);
      if (tempIdx >= 0 && tempIdx <= 50) {
        matrix_1.setFrame(NUMBERS_0_TO_50[tempIdx]);
      }
    }
  }
}