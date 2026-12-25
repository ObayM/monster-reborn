#include "../decomp.h"

/* clears bit 14 of global state flags at Command_State */
GAME_FN(0x40c050, CDECLCALL, void, sub_40c050, (void)) {
    uint32_t v = GAME_VAR(uint32_t, Command_State);
    v &= 0xffffbfffu;
    GAME_VAR(uint32_t, Command_State) = v;
}
