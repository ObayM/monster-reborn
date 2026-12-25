#include "../decomp.h"

/* returns 2 if ThreadTable_FindCurrent_494620 is non-zero, 3 if ThreadTable_FindCurrent_494470 is non-zero, else 0 */
GAME_FN(0x4946e0, CDECLCALL, uint32_t, sub_4946e0, (void)) {
    if (CALL(ThreadTable_FindCurrent_494620)) {
        return 2;
    }
    if (CALL(ThreadTable_FindCurrent_494470)) {
        return 3;
    }
    return 0;
}
