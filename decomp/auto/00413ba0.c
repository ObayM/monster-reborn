#include "../decomp.h"

/* cdecl wrapper: forwards its 4 args to a thiscall method on the object pointed to by global AttackDisplay_Instance */
GAME_FN(0x413ba0, CDECLCALL, uint32_t, AttackDisplay_ShowResult, (uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    return CALL(AttackDisplay_SetResult, (uint32_t)AttackDisplay_Instance, a, b, c, d);
}
