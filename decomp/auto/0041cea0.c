#include "../decomp.h"

/* Looks up a record sub-block and, when found, passes it to Pile_StartFlash */
GAME_FN(0x41cea0, CDECLCALL, uint32_t, CardViews_FlashPile, (int32_t index, uint32_t kind)) {
    uint32_t pile = CALL(CardViews_GetPile, index, kind);
    if (pile != 0) {
        return CALL(Pile_StartFlash, pile);
    }
    return 0;
}
