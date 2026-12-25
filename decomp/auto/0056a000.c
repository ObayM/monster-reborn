#include "../decomp.h"

GAME_FN(0x56a000, CDECLCALL, int32_t, Field_CountFreeZones, (uint32_t arg)) {
    int32_t count = 0;
    int32_t i = 0;
    do {
        if (CALL(Zone_IsFree, arg, i) != 0) {
            count++;
        }
        i++;
    } while (i < 5);
    return count;
}
