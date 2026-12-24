/**
 * Christmas animations for the hat.
 *
 * Ported from the Smart Christmas Tree by Julián Caro Linares:
 * https://github.com/jcarolinares/Christmas-Tree-Arduino-UNO-Q (python/animations.py, CC BY-SA 4.0)
 *
 * TILES  are 12x8 and play on one matrix.
 * SCENES are 36x8 and use the 3 matrices as one display. The tree has 15 matrices;
 *        here the travellers go from the left matrix to the right one.
 *
 * Every animation is a function draw(canvas, t, seed) that paints frame number t.
 * To add one, write the function and list it in TILES or SCENES at the end.
 */
#pragma once
#include <stdint.h>
#include <string.h>

namespace xmas {

constexpr int TILE_W = 12;
constexpr int TILE_H = 8;
constexpr int PANELS = 3;
constexpr int WIDE_W = TILE_W * PANELS;
constexpr int ANIM_FRAME_MS = 100;   // 10 frames per second, as on the tree

// One byte per column (left to right), bit 0 = top row: what the matrices expect
struct Canvas {
  uint8_t col[WIDE_W];
  int w;

  Canvas(int width) : w(width) { memset(col, 0, sizeof(col)); }

  void set(int x, int y, bool on = true) {
    if (x < 0 || x >= w || y < 0 || y >= TILE_H) return;
    if (on) col[x] |= 1 << y;
    else    col[x] &= ~(1 << y);
  }
  bool get(int x, int y) const {
    return x >= 0 && x < w && y >= 0 && y < TILE_H && (col[x] >> y & 1);
  }
  void rect(int x, int y, int rw, int rh, bool on = true) {
    for (int yy = y; yy < y + rh; yy++)
      for (int xx = x; xx < x + rw; xx++) set(xx, yy, on);
  }
  // ASCII art, rows ended by '\n': '#' lights a pixel, 'o' clears it, '.' is see-through
  void blit(const char* art, int x, int y) {
    int dx = 0;
    for (; *art; art++) {
      if (*art == '\n') { y++; dx = 0; continue; }
      if (*art == '#') set(x + dx, y);
      if (*art == 'o') set(x + dx, y, false);
      dx++;
    }
  }
  // Copies a 12x8 canvas onto matrix number `panel` (0 = left)
  void onPanel(int panel, const Canvas& tile) { memcpy(col + panel * TILE_W, tile.col, TILE_W); }
  bool panelUsed(int panel) const {
    for (int x = 0; x < TILE_W; x++) if (col[panel * TILE_W + x]) return true;
    return false;
  }
};

typedef void (*DrawFn)(Canvas& c, int t, uint32_t seed);

// Repeatable pseudo-random number 0..65535 for the given integers
inline uint32_t rndMix(uint32_t h, uint32_t k) {
  h = (h ^ k) * 16777619u;
  return h ^ (h >> 13);
}
inline int rnd(uint32_t a, uint32_t b, uint32_t c) {
  return (rndMix(rndMix(rndMix(2166136261u, a), b), c) * 2654435761u) >> 16;
}
inline int rnd(uint32_t a, uint32_t b) {
  return (rndMix(rndMix(2166136261u, a), b) * 2654435761u) >> 16;
}
inline int least(int a, int b) { return a < b ? a : b; }
inline int most(int a, int b) { return a > b ? a : b; }
inline int absInt(int a) { return a < 0 ? -a : a; }

// ---------------------------------------------------------------- 12x8 tiles

const char BALL[] =
  ".....##.....\n"
  "....####....\n"
  "...#oooo#...\n"
  "..#oooooo#..\n"
  "..#oooooo#..\n"
  "..#oooooo#..\n"
  "...#oooo#...\n"
  "....####....\n";

inline void ball(Canvas& c, int t, uint32_t) {
  static const int8_t SWING[6] = { 0, 1, 1, 0, -1, -1 };
  int dx = SWING[t / 3 % 6];
  c.blit(BALL, dx, 0);
  // A band of light rolls around the ball
  int band = t / 2 % 8;
  for (int y = 2; y < 7; y++) {
    int half = (y == 2 || y == 6) ? 2 : 3;
    for (int x = 6 - half; x < 6 + half; x++) {
      int k = (x + y) % 8;
      if (k == band || k == (band + 1) % 8) c.set(x + dx, y);
    }
  }
}

const char SMALL_BALL[] =
  ".#..\n"
  "####\n"
  "#oo#\n"
  "####\n";

inline void baubles(Canvas& c, int t, uint32_t) {
  static const uint8_t AT[3][2] = { {0, 0}, {4, 4}, {8, 0} };
  for (int i = 0; i < 3; i++) {
    int x = AT[i][0], y = AT[i][1];
    c.blit(SMALL_BALL, x, y);
    if (t / 4 % 3 == i) c.rect(x + 1, y + 2, 2, 1);
    c.rect(x + 1, 0, 1, y);   // the string it hangs from
  }
}

const char DEER_A[] =
  "......#.#\n"
  ".......#.\n"
  "......###\n"
  "#######..\n"
  ".######..\n"
  ".#.#.#.#.\n"
  "#..#.#..#\n";
const char DEER_B[] =
  "......#.#\n"
  ".......#.\n"
  "......###\n"
  "#######..\n"
  ".######..\n"
  "..##.##..\n"
  "...###...\n";
const char SLEIGH[] =
  "...##......\n"
  "..####.....\n"
  "...##......\n"
  "#.####...#.\n"
  "#.#####.##.\n"
  ".#########.\n"
  ".########..\n"
  "###########\n";

inline const char* deerPose(int n) { return n % 2 ? DEER_B : DEER_A; }

inline void santa(Canvas& c, int t, uint32_t) {
  int x = t % 48 - 34;
  c.blit(SLEIGH, x, 0);
  for (int i = 0; i < 2; i++) {
    int dx = x + 12 + i * 10;
    c.set(dx - 1, 4);   // reins
    c.blit(deerPose(t / 2 + i), dx, (t / 3 + i) % 2);
  }
}

const char FLAKE_A[] =
  ".....##.....\n"
  "..#..##..#..\n"
  "...#.##.#...\n"
  ".####..####.\n"
  ".####..####.\n"
  "...#.##.#...\n"
  "..#..##..#..\n"
  ".....##.....\n";
const char FLAKE_B[] =
  "...#....#...\n"
  "..#.#..#.#..\n"
  ".#..####..#.\n"
  "....#..#....\n"
  "....#..#....\n"
  ".#..####..#.\n"
  "..#.#..#.#..\n"
  "...#....#...\n";

inline void snowflake(Canvas& c, int t, uint32_t) { c.blit(t / 6 % 2 ? FLAKE_B : FLAKE_A, 0, 0); }

inline void snowfall(Canvas& c, int t, uint32_t seed) {
  static const int8_t SWAY[4] = { 0, 1, 0, -1 };
  for (int i = 0; i < 9; i++) {
    int speed = 2 + rnd(seed, i, 1) % 3;
    int y = (t / speed + rnd(seed, i, 2) % 8) % 9;
    c.set((rnd(seed, i, 3) % 12 + SWAY[(t / 4 + i) % 4] + 12) % 12, y);
  }
}

const char HOUSE[] =
  "............\n"
  ".....##.....\n"
  "...##..###..\n"
  ".##....##.#.\n"
  "##.......##.\n"
  ".#........#.\n"
  ".#........#.\n"
  "############\n";

inline void house(Canvas& c, int t, uint32_t) {
  static const uint8_t FLAKE_X[3] = { 0, 2, 11 };
  c.blit(HOUSE, 0, 0);
  c.rect(3, 5, 2, 2, t / 8 % 4 != 0);   // window light
  c.rect(7, 5, 2, 2);                   // door
  // Smoke drifts up from the chimney, snow falls on both sides
  c.set(9 + t / 4 % 2, 1 - t / 4 % 2);
  for (int i = 0; i < 3; i++) c.set(FLAKE_X[i], (t / 3 + i * 3) % 7 - 1);
}

const char PINE[] =
  ".....##.....\n"
  "....####....\n"
  ".....##.....\n"
  "....####....\n"
  "...######...\n"
  "....####....\n"
  "..########..\n"
  ".....##.....\n";

inline void tree(Canvas& c, int t, uint32_t) {
  static const uint8_t LIGHTS[8][2] = { {5, 1}, {6, 3}, {4, 4}, {7, 4}, {5, 5}, {3, 6}, {6, 6}, {8, 6} };
  c.blit(PINE, 0, 0);
  for (int i = 0; i < 8; i++)
    if ((t / 3 + i * 3) % 4 < 2) c.set(LIGHTS[i][0], LIGHTS[i][1], false);
}

const char STAR_0[] =
  "............\n"
  "............\n"
  ".....##.....\n"
  "....####....\n"
  "....####....\n"
  ".....##.....\n"
  "............\n"
  "............\n";
const char STAR_1[] =
  "............\n"
  ".....##.....\n"
  ".....##.....\n"
  "...######...\n"
  "...######...\n"
  ".....##.....\n"
  ".....##.....\n"
  "............\n";
const char STAR_2[] =
  ".....##.....\n"
  ".....##.....\n"
  "....####....\n"
  ".##########.\n"
  ".##########.\n"
  "....####....\n"
  ".....##.....\n"
  ".....##.....\n";
const char STAR_3[] =
  "..#..##..#..\n"
  "...#.##.#...\n"
  "....####....\n"
  "############\n"
  "############\n"
  "....####....\n"
  "...#.##.#...\n"
  "..#..##..#..\n";
const char* const STARS[4] = { STAR_0, STAR_1, STAR_2, STAR_3 };

inline void star(Canvas& c, int t, uint32_t) {
  static const uint8_t SIZE[7] = { 0, 1, 2, 3, 3, 2, 1 };
  c.blit(STARS[SIZE[t / 2 % 7]], 0, 0);
}

const char BELL_TOP[] =
  ".....##.....\n"
  "....####....\n"
  "...######...\n";
const char BELL_LOW[] =
  "...######...\n"
  "...######...\n"
  "..########..\n";

inline void bell(Canvas& c, int t, uint32_t) {
  static const int8_t SWING[6] = { 0, 1, 1, 0, -1, -1 };
  int s = SWING[t / 2 % 6];
  c.blit(BELL_TOP, 0, 0);
  c.blit(BELL_LOW, s, 3);   // the lower part swings further
  c.rect(5 - 2 * s, 7, 2, 1);
}

inline void cane(Canvas& c, int t, uint32_t) {
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 12; x++) {
      bool hook = (y == 0 && x >= 3 && x <= 7) || (y == 1 && x >= 2 && x <= 8)
               || (y == 2 && (x == 2 || x == 3 || x == 7 || x == 8));
      bool stem = y > 2 && (x == 7 || x == 8);
      if ((hook || stem) && (x + y + t / 2) % 4) c.set(x, y);
    }
  }
}

const char BOW[] =
  ".##..##.\n"
  ".#.##.#.\n"
  "...##...\n";

inline void gift(Canvas& c, int t, uint32_t seed) {
  int step = t % 40;
  int lift = step < 14 ? 0 : step < 32 ? least(3, (step - 14) / 2) : most(0, 3 - (step - 32));
  int shake = (step >= 8 && step < 14) ? step % 2 : 0;
  c.rect(2 + shake, 4, 8, 4);
  c.rect(5 + shake, 5, 2, 2, false);     // ribbon
  c.rect(1 + shake, 3 - lift, 10, 1);    // lid
  if (lift == 0) c.blit(BOW, 2 + shake, 0);
  if (lift == 3)                         // sparkles pop out
    for (int i = 0; i < 5; i++) c.set(1 + rnd(step / 2, i, seed) % 10, 1 + rnd(i, step / 2, seed) % 2);
}

const char SNOWMAN[] =
  "....####....\n"
  "..########..\n"
  "....#oo#....\n"
  "....####....\n"
  "...######...\n"
  "..###oo###..\n"
  "..########..\n"
  "...######...\n";

inline void snowman(Canvas& c, int t, uint32_t) {
  c.blit(SNOWMAN, 0, 0);
  c.set(1, 4);
  c.set(0, 3);
  c.set(10, 4);
  c.set(11, t / 4 % 2 ? 3 : 5);
  if (t % 30 < 3) c.rect(5, 2, 2, 1);   // blink
}

inline void candles(Canvas& c, int t, uint32_t seed) {
  for (int i = 0; i < 3; i++) {
    int x = 1 + i * 4;
    int top = i == 1 ? 3 : 4;
    c.rect(x, top + 1, 2, 7 - top);
    int f = rnd(t / 2, i, seed) % 3;
    c.set(x + (f == 1), top - 1);
    c.set(x, f ? top - 2 : top - 1);
    c.set(x + 1, f != 2 ? top - 1 : top - 2);
    if (i == 1 && f == 0) c.set(x, 0);
  }
}

const char STOCKING[] =
  "######\n"
  "######\n"
  "oooooo\n"
  ".####.\n"
  ".####.\n"
  ".#####..\n"
  ".#######\n"
  "..######\n";

inline void stocking(Canvas& c, int t, uint32_t) {
  int s = t / 4 % 4 >= 2;
  c.blit(STOCKING, 2 + s, 0);
  c.set(5 + s, 4, t / 3 % 2);
  c.set(7 + s, 6, t / 3 % 2);
  c.set(10, 1 + t / 5 % 3);
}

const char REINDEER[] =
  "#.#......#.#\n"
  "###......###\n"
  "..#.####.#..\n"
  "...######...\n"
  "...#o##o#...\n"
  "...######...\n"
  "....#oo#....\n"
  "....####....\n";

inline void reindeer(Canvas& c, int t, uint32_t) {
  c.blit(REINDEER, 0, 0);
  if (t / 3 % 2) c.rect(5, 6, 2, 1);   // the glowing nose
  if (t % 26 < 2) { c.set(4, 4); c.set(7, 4); }
}

const char GINGER_0[] =
  "....####....\n"
  "....#oo#....\n"
  "....####....\n"
  ".##########.\n"
  "....####....\n"
  "....####....\n"
  "...##..##...\n"
  "...#....#...\n";
const char GINGER_1[] =
  "..#.####....\n"
  "..#.#oo#....\n"
  "...#####....\n"
  "....#######.\n"
  "....####..#.\n"
  "....####....\n"
  "...##.##....\n"
  "..##..##....\n";
const char GINGER_2[] =
  "....####.#..\n"
  "....#oo#.#..\n"
  "....#####...\n"
  ".#######....\n"
  ".#..####....\n"
  "....####....\n"
  "....##.##...\n"
  "....##..##..\n";

inline void gingerbread(Canvas& c, int t, uint32_t) {
  static const char* const POSES[4] = { GINGER_0, GINGER_1, GINGER_0, GINGER_2 };
  c.blit(POSES[t / 3 % 4], 0, 0);
}

inline void lights(Canvas& c, int t, uint32_t) {
  for (int x = 0; x < 12; x++) {
    int dip = (x % 4 == 1 || x % 4 == 2);
    c.set(x, dip);
    c.set(x, 4 + dip);
  }
  for (int i = 0; i < 6; i++)
    if ((i + t / 3) % 3) c.rect((i % 3) * 4 + 1, i < 3 ? 2 : 6, 2, 2);
}

const char SANTA_FACE[] =
  "....#####...\n"
  "...#######..\n"
  "..########.#\n"
  "..#oooooo#..\n"
  "..#o#oo#o#..\n"
  "..########..\n"
  "..###oo###..\n"
  "....####....\n";

inline void santaFace(Canvas& c, int t, uint32_t) {
  c.blit(SANTA_FACE, 0, 0);
  if (t % 24 < 3) c.set(4, 4, false);   // wink
  if (t / 4 % 4 == 0) c.rect(5, 6, 2, 1);
}

const char HO[] =
  "#...#..###..\n"
  "#...#.#...#.\n"
  "#...#.#...#.\n"
  "#####.#...#.\n"
  "#...#.#...#.\n"
  "#...#.#...#.\n"
  "#...#..###..\n";

inline void hohoho(Canvas& c, int t, uint32_t) {
  if (t / 6 % 4 == 3) {   // !
    c.rect(5, 0, 2, 5, t / 2 % 2);
    c.rect(5, 6, 2, 2, t / 2 % 2);
    return;
  }
  c.blit(HO, 0, t / 3 % 2);
}

inline void fireplace(Canvas& c, int t, uint32_t seed) {
  c.rect(0, 0, 12, 1);
  c.rect(1, 1, 1, 7);
  c.rect(10, 1, 1, 7);
  for (int x = 3; x < 9; x++) {
    int centre = 3 - absInt(2 * x - 11) / 2;
    int height = most(1, centre + rnd(t / 2, x, seed) % 3);
    c.rect(x, 7 - height, 1, height);
  }
  c.rect(3, 7, 6, 1);
}

const char DONKEY[] =
  "........#.#.\n"
  "........#.#.\n"
  "........###.\n"
  "........#o##\n"
  ".#########..\n"
  "#.#######...\n";
const char LEGS_0[] =
  "..#.#.#.#...\n"
  "..#.#.#.#...\n";
const char LEGS_1[] =
  "..#.#.#.#...\n"
  ".#...##..#..\n";
const char LEGS_2[] =
  "...#...#....\n"
  "...#...#....\n";
const char LEGS_3[] =
  "..#.#.#.#...\n"
  "...#.#.#.#..\n";
const char* const LEGS[4] = { LEGS_0, LEGS_1, LEGS_2, LEGS_3 };

inline void drawDonkey(Canvas& c, int x, int t) {
  c.blit(DONKEY, x, 0);
  c.blit(LEGS[t / 3 % 4], x, 6);
}

inline void donkey(Canvas& c, int t, uint32_t) {
  drawDonkey(c, 0, t);
  // The star it follows
  c.set(3, 1);
  if (t / 5 % 2) c.blit(".#.\n#.#\n.#.\n", 2, 0);
}

// ------------------------------------------------- scenes across the 3 matrices

typedef void (*TravellerFn)(Canvas& c, int x, int t);

inline void tileOn(Canvas& c, int panel, DrawFn draw, int t, uint32_t seed) {
  Canvas tile(TILE_W);
  draw(tile, t, seed);
  c.onPanel(panel, tile);
}

// A few stars blinking, each in its own time
inline void night(Canvas& c, int t, uint32_t seed) {
  for (int i = 0; i < 3; i++)
    if ((t / 4 + rnd(seed, i, 5)) % 5 > 1) c.set(1 + i * 4 + rnd(seed, i, 6) % 3, rnd(seed, i, 7) % TILE_H);
}

// The travellers go right, one matrix each. They stay for a moment in every matrix,
// so they are seen whole. Matrices without a traveller get the background.
inline void parade(Canvas& c, const TravellerFn* travellers, int count, int t, int now, int stay, int speed,
                   int panels, DrawFn background) {
  Canvas strip(panels * TILE_W);
  int leg = TILE_W / speed + stay;
  int moved = now / leg * TILE_W + least(TILE_W, now % leg * speed);
  for (int i = 0; i < count; i++) travellers[i](strip, moved - TILE_W * (i + 1), t);
  for (int p = 0; p < panels; p++) {
    if (strip.panelUsed(p)) memcpy(c.col + p * TILE_W, strip.col + p * TILE_W, TILE_W);
    else tileOn(c, p, background, t, p);
  }
}

inline void drawDeer(Canvas& c, int x, int t) {
  c.blit(deerPose(t / 2), x + 2, t / 3 % 2);
  c.rect(x, 4, 2, 1);   // reins
}
inline void drawSleigh(Canvas& c, int x, int) { c.blit(SLEIGH, x, 0); }

constexpr int SANTA_LOOP = 10 * (PANELS + 3);

// Santa's sleigh crosses the hat behind two reindeer, while it snows on the rest
inline void santaRide(Canvas& c, int t, uint32_t) {
  static const TravellerFn TEAM[3] = { drawDeer, drawDeer, drawSleigh };
  parade(c, TEAM, 3, t, t % SANTA_LOOP, 4, 2, PANELS, snowfall);
}

// Snow over the whole hat, piling up along the bottom
inline void snowstorm(Canvas& c, int t, uint32_t seed) {
  static const int8_t SWAY[6] = { 0, 1, 1, 0, -1, -1 };
  for (int i = 0; i < 14; i++) {
    int speed = 1 + rnd(seed, i, 1) % 3;
    int y = (t / speed + rnd(seed, i, 2) % 10) % 10;
    c.set((rnd(seed, i, 3) % WIDE_W + SWAY[(t / 4 + i) % 6] + WIDE_W) % WIDE_W, y);
  }
  int depth = least(2, t / 40);
  for (int x = 0; x < WIDE_W; x++) {
    int d = depth ? depth + rnd(x, 7) % 2 : 0;
    c.rect(x, TILE_H - d, 1, d);
  }
}

// One long garland with blinking bulbs
inline void garland(Canvas& c, int t, uint32_t) {
  for (int x = 0; x < WIDE_W; x++) {
    int k = x % 18;
    int drop = (4 * k + 8) / 17;
    int y = x < 18 ? drop : 4 - drop;
    c.set(x, y);
    if (x % 5 == 2 && (x / 5 + t / 3) % 3) c.rect(x - 1, y + 1, 2, 2);
  }
}

inline void twinkle(Canvas& c, int t, uint32_t seed) {
  for (int y = 0; y < TILE_H; y += 2)
    for (int x = y / 2 % 2; x < WIDE_W; x += 2)
      if ((t + rnd(x, y, seed) % 40) % 40 < 11) c.set(x, y);
}

// The star on the right matrix shines, and its light goes from matrix to matrix to the left
inline void starlight(Canvas& c, int t, uint32_t) {
  static const uint8_t PULSE[7] = { 0, 1, 2, 3, 2, 1, 0 };
  static const uint8_t SHINE[5] = { 1, 2, 3, 3, 2 };
  const int cycle = 16;
  int last = PANELS - 1;
  for (int p = 0; p < last; p++) {
    int step = (t / 2 + cycle - (last - p) * 3) % cycle;
    if (step < 7) c.blit(STARS[PULSE[step]], p * TILE_W, 0);
    else tileOn(c, p, night, t, p);
  }
  int size = t / 2 % cycle < 10 ? SHINE[t / 2 % 5] : 1 + t / 5 % 2;
  c.blit(STARS[size], last * TILE_W, 0);
}

// A house, a tree and a snowman under the snow, in a different order each time
inline void village(Canvas& c, int t, uint32_t seed) {
  static const DrawFn KINDS[3] = { house, tree, snowman };
  static const uint8_t ORDERS[6][3] = { {0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0} };
  static const uint8_t FLAKE_X[4] = { 0, 1, 10, 11 };
  const uint8_t* order = ORDERS[seed % 6];
  for (int p = 0; p < PANELS; p++) {
    Canvas tile(TILE_W);
    KINDS[order[p]](tile, t + p * 7, p);
    if (order[p] != 0)   // the house brings its own snow
      for (int i = 0; i < 4; i++) tile.set(FLAKE_X[i], (t / 3 + rnd(p, i)) % 11);
    c.onPanel(p, tile);
  }
}

const char PORTAL[] =
  ".....##.....\n"
  "...######...\n"
  ".####..####.\n"
  "############\n"
  ".#........#.\n"
  ".#........#.\n"
  ".#.######.#.\n"
  ".#..####..#.\n";
const char KING_CAMEL[] =
  "............\n"
  "............\n"
  "...##....###\n"
  "..####...#..\n"
  ".#########..\n"
  "#.#######...\n";
const char CROWN_0[] =
  "#.#\n"
  "###\n";
const char CROWN_1[] =
  ".#.\n"
  "###\n";
const char CROWN_2[] =
  "###\n"
  "#.#\n";

inline void drawKing(Canvas& c, int x, int t, int which) {
  static const char* const CROWNS[3] = { CROWN_0, CROWN_1, CROWN_2 };
  c.blit(KING_CAMEL, x, 0);
  c.blit(CROWNS[which], x + 2, 0);
  c.rect(x + 9, 1, 2, 1);
  c.blit(LEGS[(t / 3 + which) % 4], x, 6);
}
inline void drawKing0(Canvas& c, int x, int t) { drawKing(c, x, t, 0); }
inline void drawKing1(Canvas& c, int x, int t) { drawKing(c, x, t, 1); }
inline void drawKing2(Canvas& c, int x, int t) { drawKing(c, x, t, 2); }

constexpr int JOURNEY_STAY = 8;
constexpr int journeyRoad(int travellers) { return (TILE_W + JOURNEY_STAY) * (PANELS - 1 + travellers); }
constexpr int journeyFrames(int travellers) { return journeyRoad(travellers) + 50; }

// The travellers cross the left and middle matrices to the stable, on the right one.
// When they arrive, stars everywhere to celebrate.
inline void journey(Canvas& c, int t, const TravellerFn* travellers, int count) {
  static const uint8_t PULSE[6] = { 0, 1, 2, 3, 2, 1 };
  int last = PANELS - 1;
  t %= journeyFrames(count);
  bool arrived = t >= journeyRoad(count);
  if (arrived) {
    for (int p = 0; p < last; p++) c.blit(STARS[PULSE[(t / 2 + p) % 6]], p * TILE_W, 0);
  } else {
    parade(c, travellers, count, t, t, JOURNEY_STAY, 1, last, night);
  }
  int x = last * TILE_W;
  c.blit(PORTAL, x, 0);
  c.rect(x + 5, 5, 2, 1);           // the baby in the manger
  if (t / (arrived ? 2 : 5) % 2) {  // and the light around
    c.set(x + 3, 5);
    c.set(x + 8, 5);
  }
}

inline void donkeyJourney(Canvas& c, int t, uint32_t) {
  static const TravellerFn DONKEYS[1] = { drawDonkey };
  journey(c, t, DONKEYS, 1);
}
inline void kings(Canvas& c, int t, uint32_t) {
  static const TravellerFn KINGS[3] = { drawKing0, drawKing1, drawKing2 };
  journey(c, t, KINGS, 3);
}

// ------------------------------------------------------------------- the lists

const DrawFn TILES[] = {
  ball, baubles, santa, snowflake, snowfall, house, tree, star, bell, cane, gift,
  snowman, candles, stocking, reindeer, gingerbread, lights, santaFace, hohoho, fireplace, donkey
};
constexpr int TILE_COUNT = sizeof(TILES) / sizeof(TILES[0]);
constexpr int TILE_FRAMES = 80;   // how long three tiles stay before the next show

struct Scene {
  DrawFn draw;
  int frames;   // length of the show, in frames
};
const Scene SCENES[] = {
  { santaRide,     SANTA_LOOP * 2 },
  { donkeyJourney, journeyFrames(1) },
  { kings,         journeyFrames(3) },
  { starlight,     96 },
  { village,       120 },
  { snowstorm,     120 },
  { garland,       80 },
  { twinkle,       80 },
};
constexpr int SCENE_COUNT = sizeof(SCENES) / sizeof(SCENES[0]);

}  // namespace xmas
