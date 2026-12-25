#include "../decomp.h"

/* forwards to a thiscall method, passing the global object at FieldView_Instance as `this` */
GAME_FN(0x4497b0, CDECLCALL, uint32_t, FieldView_ShowBlocked, (uint32_t param_1)) {
    return CALL(FieldView_SetBlockedMask, (uint32_t)FieldView_Instance, param_1);
}
