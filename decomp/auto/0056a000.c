#include "../decomp.h"

GAME_FN(0x56a000, CDECLCALL, int32_t, Field_CountFreeZones, (uint32_t side)) {
    int32_t count = 0;
    for (int32_t zone = 0; zone < 5; zone++) {
        if (CALL(Zone_IsFree, side, zone) != 0)
            count++;
    }
    return count;
}
