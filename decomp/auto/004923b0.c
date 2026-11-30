#include "../decomp.h"

/* byte field at self-0x8; swaps in value, returns the old byte */
GAME_FN(0x4923b0, THISCALL, uint8_t, Byte_Exchange_4923b0, (uint8_t *self, uint8_t value)) {
    uint8_t old = *(uint8_t *)((char *)self - 8);
    *(uint8_t *)((char *)self - 8) = value;
    return old;
}
