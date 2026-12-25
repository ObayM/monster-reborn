#include "../decomp.h"

/* constructor: sets vtables and zeroes fields */
GAME_FN(0x497820, THISCALL, void *, Canvas_Construct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x1c) = ADDR(OwnedArray_RowsVtable);
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint8_t, self, 0x24) = 0;
    FIELD(uint8_t, self, 0x2c) = 0;
    FIELD(uint8_t, self, 0x48) = 0;
    FIELD(uint32_t, self, 0x30) = 0;
    FIELD(uint32_t, self, 0x4c) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(Canvas_BaseVtable);
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x5c) = 0;
    FIELD(uint8_t, self, 0x58) = 0;
    FIELD(uint32_t, self, 0x60) = 0;
    FIELD(uint32_t, self, 0x50) = 0;
    FIELD(uint8_t, self, 0x64) = 0;
    FIELD(uint32_t, self, 0x54) = 0;
    FIELD(uint8_t, self, 0xad) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    return self;
}
