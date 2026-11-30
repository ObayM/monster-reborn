#include "../decomp.h"

/* thunk: invokes the thiscall routine at 0x44c710 on the global object at 0x5f34c8 */
GAME_FN(0x494180, CDECLCALL, uint32_t, sub_494180, (void)) {
    return CALL_THIS(0x44c710, (void *)0x5f34c8);
}
