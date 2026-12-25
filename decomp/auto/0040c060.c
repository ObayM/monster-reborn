#include "../decomp.h"

/* forwards a 16-bit global id to the object's handler, then clears flag bit 0x4000 in global Command_State */
GAME_FN(0x40c060, CDECLCALL, uint32_t, sub_40c060, (void)) {
    uint32_t obj = GAME_VAR(uint32_t, 0x5f3280);
    uint32_t ctx = *(uint32_t *)(obj + 0x133c);
    uint32_t arg = GAME_VAR(uint16_t, Event_Arg1);
    CALL(sub_48d6a0, ctx, arg);
    uint32_t v = GAME_VAR(uint32_t, Command_State);
    v &= 0xffffbfff;
    GAME_VAR(uint32_t, Command_State) = v;
    return v;
}
