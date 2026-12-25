#include "../decomp.h"

/* computes an offset: base + index, plus a table/relocation adjustment when the second field is non-negative */
GAME_FN(0x5c6cd8, CDECLCALL, int32_t, Exception_AdjustPointer, (int32_t base, const int32_t *info)) {
    int32_t index = info[1];
    int32_t result = info[0] + base;
    if (index >= 0) {
        int32_t table = *(int32_t *)(index + base);
        int32_t entry = *(int32_t *)(table + info[2]);
        result += entry + index;
    }
    return result;
}
