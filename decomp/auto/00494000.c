#include "../decomp.h"

/* forwards the first argument to two functions, the second called as a method on the first's result */
GAME_FN(0x494000, CDECLCALL, uint32_t, sub_494000, (uint32_t param_1)) {
    uint32_t r = CALL(ThreadTable_FindCurrent_494680, param_1);
    return CALL(List_RemoveByValue, (void *)(r + 0x50), param_1);
}
