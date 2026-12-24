#include "../decomp.h"

/* reads the high byte of a 16-bit table entry, zero-extended */
GAME_FN(0x40cc90, CDECLCALL, uint32_t, sub_40cc90, (uint32_t index)) {
    uint32_t v = *(const uint16_t *)(0xa584a4 + index * 2);
    return v >> 8;
}
