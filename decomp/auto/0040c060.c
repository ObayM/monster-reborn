#include "../decomp.h"

/* forwards a 16-bit global id to the object's handler, then clears flag bit 0x4000 in global Command_State */
GAME_FN(0x40c060, CDECLCALL, uint32_t, Command_LockTutorialInput, (void)) {
    uint32_t obj = (uint32_t)DuelField_Instance;
    uint32_t ctx = *(uint32_t *)(obj + 0x133c);
    uint32_t arg = Event_Arg1;
    CALL(Tutorial_SetLock, ctx, arg);
    uint32_t v = Command_State;
    v &= 0xffffbfff;
    Command_State = v;
    return v;
}
