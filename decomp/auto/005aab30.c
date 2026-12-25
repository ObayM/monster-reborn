#include "../decomp.h"

/* tries slots 0..4 until a helper accepts one; returns 1 if already valid or one is accepted, else 0 */
GAME_FN(0x5aab30, CDECLCALL, uint32_t, sub_5aab30, (uint32_t a, int32_t flag)) {
    int32_t i;
    if ((int32_t)CALL(Field_FindFreeZone, a) >= 0) {
        return 1;
    }
    i = 0;
    do {
        uint32_t r;
        if (flag != 0) {
            r = CALL(Place_CanTribute, a, a, i);
        } else {
            r = CALL(Place_CanTributeForSummon, a, a, i);
        }
        if (r != 0 && CALL(Zone_IsUsable, a, i) != 0) {
            return 1;
        }
        i++;
    } while (i <= 4);
    return 0;
}
