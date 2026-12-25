#include "../types/duel.h"

/* tokens may not be tributed for a summon */
GAME_FN(0x56a0d0, CDECLCALL, uint32_t, Place_CanTributeForSummon, (uint32_t player, uint32_t side, uint32_t idx)) {
    uint32_t kind = CALL(Card_Kind, PLACE_OF(side, idx)->card.id) & 0xffff;
    if (kind == KIND_KURIBOH_TOKEN || kind == KIND_SHEEP_TOKEN)
        return 0;
    return CALL(Place_CanTribute, player, side, idx);
}
