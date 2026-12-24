/**
 * Christmas messages for Button B, scrolling across the 3 matrices.
 *
 * Write them in plain Spanish: ñ, accents, ¡! and ¿? all work, in upper or lower case.
 * Each message is followed by a little picture, any of the 12x8 tiles of christmas_animations.h.
 */
#pragma once
#include "christmas_animations.h"

namespace xmas {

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
};
constexpr int MESSAGE_COUNT = sizeof(MESSAGES) / sizeof(MESSAGES[0]);
constexpr int PICTURE_GAP = 4;   // columns between the text and its picture

// Letters with an accent are 5 rows high, to leave room for the accent on top.
// One byte per column, bit 0 = top row.
const uint8_t GLYPH_A_ACUTE[5] = { 0xF0, 0x28, 0x2A, 0x29, 0xF0 };   // Á
const uint8_t GLYPH_E_ACUTE[5] = { 0xF8, 0xA8, 0xAA, 0xA9, 0x88 };   // É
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

// Draws the text with its first column at x, and returns the column after it
inline int drawText(Canvas& c, const char* text, int x) {
  while (*text) {
    char plain;
    const uint8_t* glyph = specialGlyph(text, plain);
    if (!glyph && plain == ' ') { x += 4; continue; }
    for (int i = 0; i < 5; i++, x++)
      if (x >= 0 && x < c.w) c.col[x] = glyph ? glyph[i] : getCharCol(plain, i);
    x++;
  }
  return x;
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
