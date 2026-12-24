/**
 * Traditional carols for the Modulino Buzzer (all in the public domain).
 *
 * From the Smart Christmas Tree by Julián Caro Linares:
 * https://github.com/jcarolinares/Christmas-Tree-Arduino-UNO-Q (python/songs.py, CC BY-SA 4.0)
 *
 * A melody is a list of notes: name, octave and ":beats" (1 beat if omitted).
 * "#" is sharp, "b" is flat, "R" is a rest and "|" separates bars (ignored).
 */
#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

namespace xmas {

struct Carol {
  const char* name;
  int bpm;
  const char* melody;
};

const Carol CAROLS[] = {
  { "Jingle Bells", 200,
    "E5 E5 E5:2 | E5 E5 E5:2 | E5 G5 C5:1.5 D5:.5 | E5:4 | "
    "F5 F5 F5:1.5 F5:.5 | F5 E5 E5 E5:.5 E5:.5 | E5 D5 D5 E5 | D5:2 G5:2 | "
    "E5 E5 E5:2 | E5 E5 E5:2 | E5 G5 C5:1.5 D5:.5 | E5:4 | "
    "F5 F5 F5:1.5 F5:.5 | F5 E5 E5 E5:.5 E5:.5 | G5 G5 F5 D5 | C5:4 " },
  { "Silent Night", 100,
    "G5:1.5 A5:.5 G5 | E5:3 | G5:1.5 A5:.5 G5 | E5:3 | D6:2 D6 | B5:3 | C6:2 C6 | G5:3 | "
    "A5:2 A5 | C6:1.5 B5:.5 A5 | G5:1.5 A5:.5 G5 | E5:3 | "
    "A5:2 A5 | C6:1.5 B5:.5 A5 | G5:1.5 A5:.5 G5 | E5:3 | "
    "D6:2 D6 | F6:1.5 D6:.5 B5 | C6:3 | E6:3 | C6:1.5 G5:.5 E5 | G5:1.5 F5:.5 D5 | C5:3 " },
  { "We Wish You a Merry Christmas", 170,
    "D5 | G5 G5:.5 A5:.5 G5:.5 F#5:.5 | E5 E5 E5 | A5 A5:.5 B5:.5 A5:.5 G5:.5 | F#5 D5 D5 | "
    "B5 B5:.5 C6:.5 B5:.5 A5:.5 | G5 E5 D5:.5 D5:.5 | E5 A5 F#5 | G5:2 D5 | "
    "G5 G5 G5 | F#5:2 F#5 | G5 F#5 E5 | D5:2 A5 | B5 A5 G5 | D6 D5 D5:.5 D5:.5 | E5 A5 F#5 | G5:3 " },
  { "Deck the Halls", 170,
    "G5:1.5 F5:.5 E5 D5 | C5 D5 E5 C5 | D5:.5 E5:.5 F5:.5 D5:.5 E5:1.5 D5:.5 | C5 B4 C5:2 | "
    "G5:1.5 F5:.5 E5 D5 | C5 D5 E5 C5 | D5:.5 E5:.5 F5:.5 D5:.5 E5:1.5 D5:.5 | C5 B4 C5:2 | "
    "D5:1.5 E5:.5 F5 D5 | E5:1.5 F5:.5 G5 D5 | E5:.5 F#5:.5 G5 A5:.5 B5:.5 C6 | B5 A5 G5:2 | "
    "G5:1.5 F5:.5 E5 D5 | C5 D5 E5 C5 | A5:.5 A5:.5 A5:.5 A5:.5 G5:1.5 F5:.5 | E5 D5 C5:2 " },
  { "O Christmas Tree", 110,
    "C5:.5 | F5:.75 F5:.25 F5:1.5 G5:.5 | A5:.75 A5:.25 A5:1.5 A5:.5 | G5:.5 A5:.5 Bb5 E5 | G5 F5:1.5 C5:.5 | "
    "F5:.75 F5:.25 F5:1.5 G5:.5 | A5:.75 A5:.25 A5:1.5 A5:.5 | G5:.5 A5:.5 Bb5 E5 | G5 F5:1.5 C6:.5 | "
    "C6:.5 A5:.5 D6:1.5 C6:.5 | C6:.75 Bb5:.25 Bb5:1.5 Bb5:.5 | Bb5:.5 G5:.5 C6:1.5 Bb5:.5 | Bb5:.75 A5:.25 A5:1.5 C5:.5 | "
    "F5:.75 F5:.25 F5:1.5 G5:.5 | A5:.75 A5:.25 A5:1.5 A5:.5 | G5:.5 A5:.5 Bb5 E5 | G5 F5:2 " },
  { "Joy to the World", 160,
    "C6:2 B5:1.5 A5:.5 | G5:3 F5 | E5:2 D5:2 | C5:3 G5 | A5:3 A5 | B5:3 B5 | C6:3 C6 | "
    "C6 B5 A5 G5 | G5:1.5 F5:.5 E5 C6 | C6 B5 A5 G5 | G5:1.5 F5:.5 E5 E5 | "
    "E5 E5 E5 E5:.5 F5:.5 | G5:3 F5:.5 E5:.5 | D5 D5 D5 D5:.5 E5:.5 | F5:3 E5:.5 D5:.5 | "
    "C5 C6:2 A5 | G5:1.5 F5:.5 E5 F5 | E5:2 D5:2 | C5:4 " },
  { "O Come, All Ye Faithful", 125,
    "G5 | G5:2 D5 G5 | A5:2 D5:2 | B5 A5 B5 C6 | B5:2 A5 G5 | G5:2 F#5 E5 | F#5 G5 A5 B5 | F#5:2 E5:1.5 D5:.5 | D5:4 | "
    "D6:2 C6 B5 | C6:2 B5:2 | A5 B5 G5 A5 | F#5:1.5 E5:.5 D5 G5 | G5 F#5 G5 A5 | G5:2 D5 B5 | "
    "B5 A5 B5 C6 | B5:2 A5 B5 | C6 B5 A5 G5 | F#5:2 G5 C6 | B5:2 A5:1.5 G5:.5 | G5:4 " },
  { "Carol of the Bells", 170,
    "Bb5 A5:.5 Bb5:.5 G5 | Bb5 A5:.5 Bb5:.5 G5 | Bb5 A5:.5 Bb5:.5 G5 | Bb5 A5:.5 Bb5:.5 G5 | "
    "D6 C6:.5 D6:.5 Bb5 | D6 C6:.5 D6:.5 Bb5 | D6 C6:.5 D6:.5 Bb5 | D6 C6:.5 D6:.5 Bb5 | "
    "Bb5 A5:.5 Bb5:.5 G5 | Bb5 A5:.5 Bb5:.5 G5 | Bb5 A5:.5 Bb5:.5 G5 | Bb5 A5:.5 Bb5:.5 G5:3 " },
};
constexpr int CAROL_COUNT = sizeof(CAROLS) / sizeof(CAROLS[0]);

struct Note {
  uint16_t freq;   // 0 = rest
  uint16_t ms;
};

// Reads the note at p and moves p past it. Returns false at the end of the melody.
inline bool readNote(const char*& p, int bpm, Note& note) {
  static const int8_t SEMITONE[7] = { 9, 11, 0, 2, 4, 5, 7 };   // A B C D E F G
  while (*p == ' ' || *p == '|') p++;
  if (!*p) return false;

  char letter = *p++;
  int semitone = letter == 'R' ? 0 : SEMITONE[letter - 'A'];
  if (*p == '#') { semitone++; p++; }
  if (*p == 'b') { semitone--; p++; }
  int octave = 4;
  if (*p >= '0' && *p <= '9') octave = *p++ - '0';
  float beats = 1;
  if (*p == ':') {
    char* end;
    beats = strtof(p + 1, &end);
    p = end;
  }
  note.freq = letter == 'R' ? 0 : lroundf(440 * powf(2, (semitone - 9) / 12.0f + octave - 4));
  note.ms = lroundf(60000.0f / bpm * beats);
  return true;
}

}  // namespace xmas
