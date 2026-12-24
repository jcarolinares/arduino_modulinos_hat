/**
 * Christmas messages for Button B, scrolling across the 3 matrices.
 *
 * Write them as plain text: ñ, accents, ë, ¡! and ¿? all work, in upper or lower case.
 * Chinese needs a drawing for each character, see CHINESE below.
 * Each message is followed by a little picture: any of the 12x8 tiles of
 * christmas_animations.h, or the ones drawn below.
 * They play in random order, all of them once before any repeats.
 */
#pragma once
#include "christmas_animations.h"

namespace xmas {

// A beating heart
inline void heart(Canvas& c, int t, uint32_t) {
  c.blit(t / 4 % 2 ?
    "............\n"
    "...##.##....\n"
    "..#######...\n"
    "..#######...\n"
    "...#####....\n"
    "....###.....\n"
    ".....#......\n" :
    "..###.###...\n"
    ".#########..\n"
    ".#########..\n"
    ".#########..\n"
    "..#######...\n"
    "...#####....\n"
    "....###.....\n"
    ".....#......\n", 0, 0);
}

// One of the fish in the river, drinking and drinking
inline void fish(Canvas& c, int t, uint32_t) {
  c.blit(
    "............\n"
    "#...####....\n"
    "##.######...\n"
    "#######o##..\n"
    "##########..\n"
    "##.######...\n"
    "#...####....\n"
    "............\n", 0, 0);
  if (t / 4 % 2) c.rect(8, 4, 2, 1, false);   // opens its mouth
  c.set(11, 3 - t / 3 % 4);                   // bubbles
}

// A pram, rocking back and forth
inline void pram(Canvas& c, int t, uint32_t) {
  c.blit(
    ".###.....##.\n"
    "####....#...\n"
    "####....#...\n"
    "#########...\n"
    "#########...\n"
    ".#######....\n"
    "..#...#.....\n"
    ".###.###....\n", t / 5 % 2, 0);
}

// A rocket goes up and bursts
inline void fireworks(Canvas& c, int t, uint32_t seed) {
  int step = t % 16;
  int x = 5 + rnd(t / 16, seed) % 3 - 1;
  if (step < 5) { c.rect(x, 7 - step, 1, 2); return; }
  int r = (step - 5) / 2;
  if (r > 4) return;
  static const int8_t RAYS[8][2] = { {1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1} };
  for (int i = 0; i < 8; i++) {
    c.set(x + RAYS[i][0] * r, 3 + RAYS[i][1] * r);
    if (r > 1) c.set(x + RAYS[i][0] * (r - 1), 3 + RAYS[i][1] * (r - 1));
  }
}

// A football rolling back and forth: the same drawing, turned a quarter at a time
const char FOOTBALL_0[] =
  "..####..\n"
  ".#.##.#.\n"
  "#..##..#\n"
  "########\n"
  "#.####.#\n"
  "#.#..#.#\n"
  ".##..##.\n"
  "..####..\n";
const char FOOTBALL_1[] =
  "..####..\n"
  ".#..#.#.\n"
  "#####..#\n"
  "#..#####\n"
  "#..#####\n"
  "#####..#\n"
  ".#..#.#.\n"
  "..####..\n";
const char FOOTBALL_2[] =
  "..####..\n"
  ".##..##.\n"
  "#.#..#.#\n"
  "#.####.#\n"
  "########\n"
  "#..##..#\n"
  ".#.##.#.\n"
  "..####..\n";
const char FOOTBALL_3[] =
  "..####..\n"
  ".#.#..#.\n"
  "#..#####\n"
  "#####..#\n"
  "#####..#\n"
  "#..#####\n"
  ".#.#..#.\n"
  "..####..\n";

inline void football(Canvas& c, int t, uint32_t) {
  static const char* const POSES[4] = { FOOTBALL_0, FOOTBALL_1, FOOTBALL_2, FOOTBALL_3 };
  int k = t / 3 % 8;
  int x = k < 4 ? k : 8 - k;
  c.blit(POSES[x % 4], x, 0);
}

struct Message {
  const char* text;
  DrawFn picture;
};

const Message MESSAGES[] = {
  { "Feliz Navidad", tree },
  { "Con mi burrito sabanero voy camino de Belén", donkey },
  { "Deja algo de turrón", gift },
  { "Próspero año nuevo", star },
  { "Tuki Tuki Tuki Tuki", bell },
  { "Bienvenida Lola", heart },
  { "Hay tiempo para comer", gingerbread },
  { "Beben y beben y vuelven a beber", fish },
  { "Buon natale a tutti", santaFace },
  { "Joyeux noël", snowman },
  { "圣诞快乐", candles },
  { "Hala Madrid", ball },
  { "Bebé a bordo", pram },
  { "Feliz 2027", fireworks },
  { "Aupa Deportivo Guadalajara", football },
};
constexpr int MESSAGE_COUNT = sizeof(MESSAGES) / sizeof(MESSAGES[0]);
constexpr int PICTURE_GAP = 4;   // columns between the text and its picture

// Letters with an accent are 5 rows high, to leave room for the accent on top.
// One byte per column, bit 0 = top row.
const uint8_t GLYPH_A_ACUTE[5] = { 0xF0, 0x28, 0x2A, 0x29, 0xF0 };   // Á
const uint8_t GLYPH_E_ACUTE[5] = { 0xF8, 0xA8, 0xAA, 0xA9, 0x88 };   // É
const uint8_t GLYPH_E_DIAER[5] = { 0xF8, 0xA9, 0xA8, 0xA9, 0x88 };   // Ë
const uint8_t GLYPH_I_ACUTE[5] = { 0x00, 0x88, 0xFA, 0x89, 0x00 };   // Í
const uint8_t GLYPH_O_ACUTE[5] = { 0x70, 0x88, 0x8A, 0x89, 0x70 };   // Ó
const uint8_t GLYPH_U_ACUTE[5] = { 0x78, 0x80, 0x82, 0x81, 0x78 };   // Ú
const uint8_t GLYPH_N_TILDE[5] = { 0xFA, 0x11, 0x21, 0x42, 0xF9 };   // Ñ
const uint8_t GLYPH_EXCLAM[5]  = { 0x00, 0x00, 0xBF, 0x00, 0x00 };   // !
const uint8_t GLYPH_EXCLAM2[5] = { 0x00, 0x00, 0xFD, 0x00, 0x00 };   // ¡
const uint8_t GLYPH_QUEST[5]   = { 0x02, 0x01, 0xB1, 0x09, 0x06 };   // ?
const uint8_t GLYPH_QUEST2[5]  = { 0x60, 0x90, 0x8D, 0x80, 0x40 };   // ¿
const uint8_t GLYPH_COMMA[5]   = { 0x00, 0x80, 0x60, 0x00, 0x00 };   // ,
const uint8_t GLYPH_DOT[5]     = { 0x00, 0xC0, 0xC0, 0x00, 0x00 };   // .

// Reads one character (UTF-8) and moves p past it. Letters A-Z and digits come from
// the hat's own font, getCharCol(); the rest from the glyphs above.
inline const uint8_t* specialGlyph(const char*& p, char& plain) {
  uint8_t ch = *p++;
  plain = ' ';
  if (ch == 0xC3 && *p) {   // accented letters, É and é alike
    switch ((uint8_t)*p++ | 0x20) {
      case 0xA1: return GLYPH_A_ACUTE;
      case 0xA9: return GLYPH_E_ACUTE;
      case 0xAB: return GLYPH_E_DIAER;
      case 0xAD: return GLYPH_I_ACUTE;
      case 0xB3: return GLYPH_O_ACUTE;
      case 0xBA: return GLYPH_U_ACUTE;
      case 0xB1: return GLYPH_N_TILDE;
    }
    return nullptr;
  }
  if (ch == 0xC2 && *p) {
    switch ((uint8_t)*p++) {
      case 0xA1: return GLYPH_EXCLAM2;
      case 0xBF: return GLYPH_QUEST2;
    }
    return nullptr;
  }
  switch (ch) {
    case '!': return GLYPH_EXCLAM;
    case '?': return GLYPH_QUEST;
    case ',': return GLYPH_COMMA;
    case '.': return GLYPH_DOT;
  }
  plain = ch;
  return nullptr;
}

// Chinese characters, simplified to 8 rows
struct ChineseGlyph {
  const char* character;
  const char* art;
};
const ChineseGlyph CHINESE[] = {
  { "圣",
    ".#######.\n"
    "..#...#..\n"
    "...#.#...\n"
    "..##.##..\n"
    "##..#..##\n"
    "..#####..\n"
    "....#....\n"
    "#########\n" },
  { "诞",
    ".#..###...##\n"
    "......#.##..\n"
    "##...#....#.\n"
    ".#..###.#.##\n"
    ".#....#.#.#.\n"
    ".#..#.#.####\n"
    ".##..#......\n"
    ".#..#.######\n" },
  { "快",
    ".#....#...\n"
    ".#..#####.\n"
    "###...#.#.\n"
    "##....#.#.\n"
    ".#.#######\n"
    ".#....#...\n"
    ".#...#.#..\n"
    ".#.##...##\n" },
  { "乐",
    ".....###.\n"
    ".####....\n"
    ".#.......\n"
    ".#..#....\n"
    ".########\n"
    "....#....\n"
    "..#.#.#..\n"
    ".#.##..#.\n" },
};

// The drawing of the Chinese character at p, moving p past it; nullptr if there is none
inline const char* chineseArt(const char*& p) {
  for (const ChineseGlyph& g : CHINESE) {
    size_t bytes = strlen(g.character);
    if (!strncmp(p, g.character, bytes)) { p += bytes; return g.art; }
  }
  return nullptr;
}

// Draws the text with its first column at x, and returns the column after it
inline int drawText(Canvas& c, const char* text, int x) {
  while (*text) {
    if (const char* art = chineseArt(text)) {
      c.blit(art, x, 0);
      x += strchr(art, '\n') - art + 2;
      continue;
    }
    char plain;
    const uint8_t* glyph = specialGlyph(text, plain);
    if (!glyph && plain == ' ') { x += 4; continue; }
    for (int i = 0; i < 5; i++, x++)
      if (x >= 0 && x < c.w) c.col[x] = glyph ? glyph[i] : getCharCol(plain, i);
    x++;
  }
  return x;
}

// Between messages: a few blinking stars and slow snow, so the hat does not look switched off
constexpr int QUIET_FLAKES = 9;

inline void quietNight(Canvas& c, int t, uint32_t seed) {
  static const int8_t SWAY[4] = { 0, 1, 0, -1 };
  for (int p = 0; p < PANELS; p++) tileOn(c, p, night, t, seed * PANELS + p);
  for (int i = 0; i < QUIET_FLAKES; i++) {
    int speed = 3 + rnd(seed, i, 1) % 3;
    int y = (t / speed + rnd(seed, i, 2) % 9) % 9;
    c.set(i * WIDE_W / QUIET_FLAKES + rnd(seed, i, 3) % 4 + SWAY[(t / 8 + i) % 4], y);   // spread over the hat
  }
}

// Draws frame number `step` of a message: it enters from the right and leaves on the left.
// Returns false once it has gone.
inline bool drawMessage(Canvas& c, const Message& m, int step) {
  int x = drawText(c, m.text, WIDE_W - step) + PICTURE_GAP;
  Canvas picture(TILE_W);
  m.picture(picture, step, 0);
  for (int i = 0; i < TILE_W; i++) {
    // Mirrored, so that the donkey walks the way the text moves
    int col = x + i;
    if (col >= 0 && col < c.w) c.col[col] = picture.col[TILE_W - 1 - i];
  }
  return x + TILE_W > 0;
}

}  // namespace xmas
