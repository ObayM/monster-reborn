#include "../decomp.h"

/* the first free spell zone of a player, -1 when all five are taken */
GAME_FN(0x56a400, CDECLCALL, int32_t, Field_FindFreeSpellZone, (uint32_t player)) {
    for (int32_t place = 5; place < 10; place++) {
        if (CALL(Place_IsEmpty, player, place) != 0) {
            return place;
        }
    }
    return -1;
}
