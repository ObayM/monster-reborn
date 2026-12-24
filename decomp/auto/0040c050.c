#include "../decomp.h"

/* clears bit 14 of global state flags at 0xa558ac */
GAME_FN(0x40c050, CDECLCALL, void, sub_40c050, (void)) {
    uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
    v &= 0xffffbfffu;
    GAME_VAR(uint32_t, 0xa558ac) = v;
}
