#include "../decomp.h"

/* a free monster zone, or a tribute that makes one */
GAME_FN(0x5aab30, CDECLCALL, uint32_t, Summon_HasRoom, (uint32_t player, int32_t any_tribute)) {
    if ((int32_t)CALL(Field_FindFreeZone, player) >= 0) return 1;
    for (int32_t place = 0; place <= 4; place++) {
        uint32_t can_tribute;
        if (any_tribute != 0) can_tribute = CALL(Place_CanTribute, player, player, place);
        else can_tribute = CALL(Place_CanTributeForSummon, player, player, place);
        if (can_tribute != 0 && CALL(Zone_IsUsable, player, place) != 0) return 1;
    }
    return 0;
}
