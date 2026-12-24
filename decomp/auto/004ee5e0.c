#include "../decomp.h"

/* updates a packed bitfield word: bits 10-9 replaced with (param & 0xfc) << 2, other bits preserved */
GAME_FN(0x4ee5e0, THISCALL, void, Bitfield_Set_4ee5e0, (uint16_t *self, uint32_t param)) {
    uint16_t old = *self;
    uint32_t n = ((param & 0xff) & 0xfc) << 2;
    *self = (uint16_t)(n | (old & 0x7c1f));
}
