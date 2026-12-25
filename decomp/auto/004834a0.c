#include "../decomp.h"

/* saves the current object, calls a teardown routine, then returns the saved value */
GAME_FN(0x4834a0, CDECLCALL, uint32_t, sub_4834a0, (void)) {
    uint32_t u = CALL(sub_483440, GAME_VAR(uint32_t, 0x5f33fc));
    CALL(sub_5bee30);
    return u;
}
