#include "../decomp.h"

/* tail-calls the method at 0x540e80 with `this` = 0x5f25a8 */
GAME_FN(0x401dd0, CDECLCALL, uint32_t, sub_401dd0, (void)) {
    return CALL_THIS(0x540e80, (void *)0x5f25a8);
}
