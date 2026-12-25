#include "../decomp.h"

/* builds the 32x32x32 table at 0x606e04 mapping each 15-bit color to the nearest system palette entry */
GAME_FN(0x547020, CDECLCALL, void, Palette_BuildNearest, (void)) {
    uint8_t pal[1024];
    uint32_t hdc = WIN32(GetDC, 0);
    if (hdc == 0) return;
    int32_t count = (int32_t)WIN32(GetSystemPaletteEntries, hdc, 0, 0x100, pal);
    WIN32(ReleaseDC, 0, hdc);
    if (count == 0) return;
    for (uint32_t ri = 0; ri < 0x20; ri++) {
        uint32_t base = ri << 10;
        for (uint32_t gi = 0; gi < 0x20; gi++) {
            for (uint32_t bi = 0; bi < 0x20; bi++) {
                int32_t red = (uint8_t)(ri << 3);
                int32_t green = (uint8_t)(gi << 3);
                int32_t blue = (uint8_t)(bi << 3);
                uint8_t best = 0;
                int32_t best_dist = 0x7fffffff;
                for (int32_t i = 0; i < count; i++) {
                    int32_t dr = red - pal[i * 4];
                    int32_t db = blue - pal[i * 4 + 2];
                    int32_t dg = green - pal[i * 4 + 1];
                    if (dr < 0) dr = -dr;
                    if (db < 0) db = -db;
                    if (dg < 0) dg = -dg;
                    int32_t dist = dr + db + dg;
                    if (dist < best_dist) {
                        best_dist = dist;
                        best = (uint8_t)i;
                    }
                }
                GAME_VAR(uint8_t, ADDR(Palette_Nearest555) + base + gi * 0x20 + bi) = best;
            }
        }
    }
}
