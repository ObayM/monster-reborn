#include "../decomp.h"

GAME_FN(0x56a650, CDECLCALL, void, Place_MoveToGraveOrBanished, (uint32_t player, uint32_t place, uint32_t banished)) {
    if (banished != 0) {
        CALL(Place_MoveToBanished, player, place);
        return;
    }
    CALL(Place_MoveToGrave, player, place);
}
