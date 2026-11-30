#include "../decomp.h"

/* forwards to a thiscall method, passing the global object at 0x5f3244 as `this` */
GAME_FN(0x4497b0, CDECLCALL, uint32_t, sub_4497b0, (uint32_t param_1)) {
    return CALL_THIS(0x4497d0, GAME_VAR(uint32_t, 0x5f3244), param_1);
}
