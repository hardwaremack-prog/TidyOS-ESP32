// TidyOS: save what's on the screen as a 16-colour .bmp (read straight from screen memory, row by row)
#include "fabgl.h"
#include "core.h"
#include "config.h"

RGB888 themePal(int i);

static inline int pixAt(const uint8_t * r, int x)
{
  switch (gColors) {
    case 2:  return (r[x >> 3] >> (7 - (x & 7))) & 1;
    case 4:  return (r[x >> 2] >> (6 - 2 * (x & 3))) & 3;
    case 8:  { int k = (x >> 3) * 3; uint32_t v = r[k] | (r[k + 1] << 8) | (r[k + 2] << 16); return (v >> (21 - 3 * (x & 7))) & 7; }
    default: return (r[x >> 1] >> ((x & 1) ? 0 : 4)) & 15;
  }
}

bool screenSaveBMP(const char * path)
{
  FILE * f = fopen(path, "wb");
  if (!f) return false;
  const int W = SCREEN_W, H = SCREEN_H, RB = W / 2;
  uint8_t h[54 + 64];
  memset(h, 0, sizeof(h));
  auto le32 = [&](int o, uint32_t v) { h[o] = v; h[o + 1] = v >> 8; h[o + 2] = v >> 16; h[o + 3] = v >> 24; };
  h[0] = 'B'; h[1] = 'M';
  le32(2, sizeof(h) + RB * H); le32(10, sizeof(h)); le32(14, 40); le32(18, W); le32(22, H);
  h[26] = 1; h[28] = 4;                                  // 1 plane, 4 bits a pixel
  le32(34, RB * H); le32(38, 2835); le32(42, 2835); le32(46, 16);
  int n = gColors >= 2 && gColors <= 16 ? gColors : 16;
  for (int i = 0; i < 16; ++i) {
    RGB888 c = i < n ? themePal(i) : RGB888(0, 0, 0);
    h[54 + i * 4] = c.B; h[55 + i * 4] = c.G; h[56 + i * 4] = c.R;
  }
  bool ok = fwrite(h, 1, sizeof(h), f) == sizeof(h);
  uint8_t out[SCREEN_W / 2];
  for (int y = H - 1; y >= 0 && ok; --y) {               // .bmp rows go bottom to top
    const uint8_t * r = (const uint8_t *)fabgl::VGAPalettedController::sgetScanline(y);
    for (int x = 0; x < W; x += 2) out[x >> 1] = (pixAt(r, x) << 4) | pixAt(r, x + 1);
    ok = fwrite(out, 1, RB, f) == (size_t)RB;
  }
  if (fclose(f) != 0) ok = false;
  if (!ok) remove(path);
  return ok;
}

// ---------------------------------------------------------------------- .png (much smaller than .bmp)
// A palette PNG at the screen's own colour depth (1, 2 or 4 bits a pixel), compressed with a small
// deflate of its own: fixed Huffman codes, and repeats taken from the pixel just before (runs) or the
// row above - which is how a desktop screenshot repeats. A full screen comes out around 10-30 KB instead
// of 150 KB, and needs only two rows of memory. Any program (and TidyOS's Pictures) opens it.
namespace png {
static const uint32_t C16[16] = { 0x00000000, 0x1DB71064, 0x3B6E20C8, 0x26D930AC, 0x76DC4190, 0x6B6B51F4, 0x4DB26158, 0x5005713C,
                                  0xEDB88320, 0xF00F9344, 0xD6D6A3E8, 0xCB61B38C, 0x9B64C2B0, 0x86D3D2D4, 0xA00AE278, 0xBDBDF21C };
static uint32_t crcAdd(uint32_t c, const uint8_t * p, size_t n)
{
  while (n--) { c ^= *p++; c = (c >> 4) ^ C16[c & 15]; c = (c >> 4) ^ C16[c & 15]; }
  return c;
}
struct Writer {
  FILE * f;
  bool ok = true;
  uint8_t idat[1024]; int n = 0;              // compressed bytes waiting to go out as an IDAT chunk
  uint32_t bits = 0; int nb = 0;
  uint32_t a1 = 1, a2 = 0;                     // Adler-32 of the raw data
  void be32(uint8_t * p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
  void chunk(const char * type, const uint8_t * d, uint32_t len) {
    uint8_t h[8]; be32(h, len); memcpy(h + 4, type, 4);
    uint32_t c = crcAdd(0xFFFFFFFF, h + 4, 4); c = crcAdd(c, d, len);
    uint8_t t[4]; be32(t, ~c);
    if (fwrite(h, 1, 8, f) != 8 || (len && fwrite(d, 1, len, f) != len) || fwrite(t, 1, 4, f) != 4) ok = false;
  }
  void flush() { if (n) chunk("IDAT", idat, n); n = 0; }
  void byte(uint8_t b) { idat[n++] = b; if (n == (int)sizeof(idat)) flush(); }
  void put(uint32_t v, int k) { bits |= v << nb; nb += k; while (nb >= 8) { byte(bits & 255); bits >>= 8; nb -= 8; } }
  void huff(uint32_t code, int len) { uint32_t r = 0; for (int i = 0; i < len; ++i) r |= ((code >> i) & 1) << (len - 1 - i); put(r, len); }
  void lit(int v) {
    if (v < 144) huff(0x30 + v, 8); else if (v < 256) huff(0x190 + v - 144, 9);
    else if (v < 280) huff(v - 256, 7); else huff(0xC0 + v - 280, 8);
  }
  void match(int len, int dist) {
    static const uint16_t LB[29] = { 3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258 };
    static const uint8_t  LE[29] = { 0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0 };
    static const uint16_t DB[30] = { 1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577 };
    static const uint8_t  DE[30] = { 0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13 };
    int i = 28; while (LB[i] > len) --i;
    lit(257 + i); if (LE[i]) put(len - LB[i], LE[i]);
    int d = 29; while (DB[d] > dist) --d;
    huff(d, 5); if (DE[d]) put(dist - DB[d], DE[d]);
  }
  void adler(const uint8_t * p, int k) { while (k--) { a1 = (a1 + *p++) % 65521; a2 = (a2 + a1) % 65521; } }
};
}

// saves the screen area (x, y, w, h) as a .png; false if it couldn't be written
bool screenSavePNG(const char * path, int x0, int y0, int w, int h)
{
  if (w <= 0 || h <= 0) return false;
  FILE * f = fopen(path, "wb");
  if (!f) return false;
  int nc = gColors >= 2 && gColors <= 16 ? gColors : 16;
  int bd = nc <= 2 ? 1 : nc <= 4 ? 2 : 4;
  int rb = (w * bd + 7) / 8, stride = rb + 1;           // a row: filter byte (0 = none) + pixels
  uint8_t * rows = (uint8_t *)malloc(stride * 2);
  if (!rows) { fclose(f); remove(path); return false; }
  uint8_t * prev = rows, * cur = rows + stride;
  png::Writer z; z.f = f;
  static const uint8_t SIG[8] = { 0x89, 'P', 'N', 'G', 13, 10, 26, 10 };
  if (fwrite(SIG, 1, 8, f) != 8) z.ok = false;
  uint8_t ih[13]; z.be32(ih, w); z.be32(ih + 4, h); ih[8] = bd; ih[9] = 3; ih[10] = ih[11] = ih[12] = 0;
  z.chunk("IHDR", ih, 13);
  uint8_t pl[48];
  int np = 1 << bd; if (np > nc) np = nc;
  for (int i = 0; i < np; ++i) { RGB888 c = themePal(i); pl[i * 3] = c.R; pl[i * 3 + 1] = c.G; pl[i * 3 + 2] = c.B; }
  z.chunk("PLTE", pl, np * 3);
  z.byte(0x78); z.byte(0x01);                             // zlib, then one fixed-Huffman block
  z.put(1, 1); z.put(1, 2);
  for (int y = 0; y < h && z.ok; ++y) {
    const uint8_t * r = (const uint8_t *)fabgl::VGAPalettedController::sgetScanline(y0 + y);
    memset(cur, 0, stride);
    for (int x = 0; x < w; ++x) {
      int v = pixAt(r, x0 + x);
      int bit = x * bd;
      cur[1 + (bit >> 3)] |= v << (8 - bd - (bit & 7));
    }
    z.adler(cur, stride);
    for (int i = 0; i < stride; ) {
      int run = 0, up = 0;
      if (i > 0) while (i + run < stride && run < 258 && cur[i + run] == cur[i + run - 1]) ++run;
      if (y > 0) while (i + up < stride && up < 258 && cur[i + up] == prev[i + up]) ++up;
      if (up >= 3 && up >= run) { z.match(up, stride); i += up; }
      else if (run >= 3) { z.match(run, 1); i += run; }
      else z.lit(cur[i++]);
    }
    uint8_t * t = prev; prev = cur; cur = t;
    if ((y & 31) == 31) vTaskDelay(1);
  }
  z.lit(256);                                             // end of block
  if (z.nb) z.put(0, 8 - z.nb);
  uint8_t ad[4]; z.be32(ad, (z.a2 << 16) | z.a1);
  for (int i = 0; i < 4; ++i) z.byte(ad[i]);
  z.flush();
  z.chunk("IEND", nullptr, 0);
  free(rows);
  bool ok = z.ok;
  if (fclose(f) != 0) ok = false;
  if (!ok) remove(path);
  return ok;
}
