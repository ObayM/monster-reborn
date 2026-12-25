#include "../decomp.h"

/* clears bit 14 of global state flags at Command_State */
GAME_FN(0x40c050, CDECLCALL, void, Command_Skip, (void)) {
    uint32_t v = Command_State;
    v &= 0xffffbfffu;
    Command_State = v;
}
