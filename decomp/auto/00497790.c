#include "../decomp.h"

/* Grid_GetCell: returns the 32-bit cell at (x, y) in a width*height grid, or 0 if out of bounds */
GAME_FN(0x497790, THISCALL, uint32_t, Grid_GetCell_497790, (uint8_t *self, int32_t x, int32_t y)) {
    int32_t width = FIELD(int32_t, self, 0x14);
    int32_t height = FIELD(int32_t, self, 0x18);
    if (x < 0 || y < 0 || x >= width || y >= height) {
        return 0;
    }
    return ((uint32_t *)FIELD(uint32_t, self, 0x8))[width * y + x];
}
