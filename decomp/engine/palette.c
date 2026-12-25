/* Color tables, nearest palette color */
#include "../decomp.h"

/* builds the colour lookup tables: byte tables for multiply and inverse scaling, a signed variant of the
 * multiply table, and the 5-6-5 / 5-5-5 short tables for sixteen intensity levels */
GAME_FN(0x546d70, CDECLCALL, void, Blit_BuildColorTables, (void)) {
    uint8_t *mulTable = (uint8_t *)ADDR(Pixel_MulTable);
    uint8_t *inverseTable = (uint8_t *)ADDR(Pixel_InverseTable);
    /* signed multipliers: half a 0x200-byte row hangs below the table, so a row is centred on factor 0 */
    uint8_t *signedTable = (uint8_t *)0x60ef03;
    int m, e;

    for (int color = 0; color < 256; color++) {
        int down = 255 * color;
        int up = 0;
        for (int level = 0; level < 256; level++) {
            uint8_t v = (uint8_t)(up / 255);
            mulTable[color + 0x100 * level] = v;
            signedTable[color + 0x200 * level] = v;
            inverseTable[color + 0x100 * level] = (uint8_t)(down / 255);
            down -= color;
            up += color;
        }
    }

    /* the negated factors: row for level gets the inverse of the row one step up */
    for (int color = 1; color < 256; color++) {
        int row = 0;
        uint8_t *p = mulTable + color;
        do {
            uint8_t v = *p;
            int idx = row - color;
            row += 0x200;
            p += 0x100;
            signedTable[idx] = (uint8_t)(~v + 1);
        } while (row < 0x20000);
    }

    /* 5-6-5: one pass fills the whole table at full intensity */
    int16_t *table565 = (int16_t *)0x62ee04;
    int level = 0;
    do {
        int red = 0;
        int reds = 0x20;
        do {
            int redPart = (red / 15) << 6;
            int green = 0;
            int greens = 0x40;
            do {
                int greenPart = ((green / 15) + redPart) << 5;
                e = 0;
                for (m = 0; m < 0x20; m++) {
                    *table565++ = (int16_t)(e / 15 + greenPart);
                    e += level;
                }
                green += level;
                greens--;
            } while (greens != 0);
            red += level;
            reds--;
        } while (reds != 0);
        level++;
    } while ((int32_t)(uintptr_t)table565 < 0x82ee04);

    /* 5-5-5: sixteen levels, each written twice, one 0x8000-entry copy beside the other */
    int16_t *table555 = (int16_t *)0x83ee04;
    level = 0;
    do {
        int16_t *p = table555;
        int red = 0;
        int reds = 0x20;
        do {
            int redPart = (red / 15) << 5;
            int green = 0;
            int greens = 0x20;
            do {
                int greenPart = ((green / 15) + redPart) << 5;
                e = 0;
                for (m = 0; m < 0x20; m++) {
                    int16_t v = (int16_t)(e / 15 + greenPart);
                    p[-0x8000] = v;
                    *p = v;
                    p++;
                    e += level;
                }
                green += level;
                greens--;
            } while (greens != 0);
            red += level;
            reds--;
        } while (reds != 0);
        table555 += 0x10000;
        level++;
    } while ((int32_t)(uintptr_t)table555 < 0xa3ee04);
}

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
