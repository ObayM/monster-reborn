#include "../decomp.h"

GAME_FN(0x56a650, CDECLCALL, void, Place_MoveToGraveOrBanished, (uint32_t a, uint32_t b, uint32_t flag)) {
    if (flag != 0) {
        CALL(Place_MoveToBanished, a, b);
        return;
    }
    CALL(Place_MoveToGrave, a, b);
}
