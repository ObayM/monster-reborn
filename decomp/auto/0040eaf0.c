#include "../decomp.h"

/* initializes a struct's fields at offsets 0x6c..0x78 */
GAME_FN(0x40eaf0, THISCALL, void, ImageList_SetLoadOptions, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c)) {
    FIELD(uint32_t, self, 0x70) = a;
    FIELD(uint8_t, self, 0x6c) = 1;
    FIELD(uint32_t, self, 0x74) = b;
    FIELD(uint32_t, self, 0x78) = c;
}
