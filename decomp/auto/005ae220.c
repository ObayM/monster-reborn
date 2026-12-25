#include "../decomp.h"

/* returns 1 if the card passes check Card_IsSpecial_567620, or its id is one of 0x4db, 0x2df, 0x492, 0x585 */
GAME_FN(0x5ae220, CDECLCALL, uint32_t, sub_5ae220, (uint32_t card)) {
    if (CALL(Card_IsSpecial_567620, card, 0xffffffff) != 0) {
        return 1;
    }
    uint32_t id = CALL(Card_GetId, card) & 0xffff;
    if ((int32_t)id > 0x4db) {
        if (id == 0x585) return 1;
        return 0;
    }
    if (id == 0x4db || id == 0x2df || id == 0x492) return 1;
    return 0;
}
