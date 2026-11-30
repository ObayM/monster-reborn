#include "../decomp.h"

/* builds a 32x32x32 RGB555-ish lookup table (at 0x606e04) mapping each color to the nearest system palette index */
GAME_FN(0x547020, CDECLCALL, void, BuildNearestPaletteTable_547020, (void)) {
    uint8_t pal[1024];
    uint32_t hdc = CALL_STD(GAME_VAR(uint32_t, 0x5da274), 0);
    if (hdc == 0) return;
    int32_t n = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da018), hdc, 0, 0x100, pal);
    CALL_STD(GAME_VAR(uint32_t, 0x5da270), 0, hdc);
    if (n == 0) return;
    for (uint32_t a = 0; a < 0x20; a++) {
        int32_t base = (int32_t)(a << 10);
        for (int32_t b = 0; b < 0x20; b++) {
            for (int32_t c = 0; c < 0x20; c++) {
                int32_t r = (uint8_t)(a << 3);
                int32_t g = (uint8_t)(b << 3);
                int32_t bl = (uint8_t)(c << 3);
                uint8_t best = 0;
                int32_t bestd = 0x7fffffff;
                for (int32_t i = 0; i < n; i++) {
                    int32_t d1 = r - pal[i * 4];
                    int32_t d2 = bl - pal[i * 4 + 2];
                    int32_t d3 = g - pal[i * 4 + 1];
                    if (d1 < 0) d1 = -d1;
                    if (d2 < 0) d2 = -d2;
                    if (d3 < 0) d3 = -d3;
                    int32_t d = d1 + d2 + d3;
                    if (d < bestd) {
                        bestd = d;
                        best = (uint8_t)i;
                    }
                }
                GAME_VAR(uint8_t, 0x606e04 + base + b * 0x20 + c) = best;
            }
        }
    }
}
