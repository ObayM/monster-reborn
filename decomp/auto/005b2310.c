#include "../types/chain.h"

// whether the computer wants Chain Destruction: the other player summoned
// a monster it still has copies of in its deck and that has 2000 attack or less
GAME_FN(0x5b2310, CDECLCALL, uint32_t, Cpu_WantsChainDestruction, (Effect *effect)) {
    if (CHAIN_STATE.trigger_count == 0)
        return 0;

    for (uint32_t i = 0; i < CHAIN_STATE.trigger_count; i++) {
        uint32_t kind = CHAIN_STATE.trigger_kinds[i];
        if (kind < TRIGGER_NORMAL_SUMMON || kind > TRIGGER_SPECIAL_SUMMON)
            continue;

        uint32_t spot = (uint32_t)CHAIN_STATE.trigger_places[i];
        uint32_t player = (spot >> 8) & 1;
        if (player == effect->player)
            continue;
        uint32_t place = (spot >> 9) & 0xf;

        Place *summoned = PLACE_OF(player, place);
        if (!summoned->face_up)
            continue;
        if (!CALL(Place_CanBeTargeted, player, place))
            continue;
        if ((int32_t)CALL(Monster_Attack, player, place) > 2000)
            continue;

        uint32_t card_kind = CALL(Card_Kind, summoned->card.id);
        if (CALL(Deck_CountKind, player, card_kind) != 0)
            return 1;
    }
    return 0;
}
