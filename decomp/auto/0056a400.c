#include "../decomp.h"

GAME_FN(0x56a400, CDECLCALL, int32_t, Field_FindFreeSpellZone, (uint32_t param_1)) {
    int32_t i = 5;
    do {
        if (CALL(Place_IsEmpty, param_1, i) != 0) {
            return i;
        }
        i++;
    } while (i < 10);
    return -1;
}
