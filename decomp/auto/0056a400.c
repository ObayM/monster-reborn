#include "../decomp.h"

/* returns the first index in 5..9 for which the helper at 0x56a3c0 returns nonzero, else -1 */
GAME_FN(0x56a400, CDECLCALL, int32_t, sub_56a400_56a400, (uint32_t param_1)) {
    int32_t i = 5;
    do {
        if (CALL_CDECL(0x56a3c0, param_1, i) != 0) {
            return i;
        }
        i++;
    } while (i < 10);
    return -1;
}
