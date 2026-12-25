#include "../types/chain.h"

/* Lays an answer that came over the network on the chain, or among the waiting effects */
GAME_FN(0x5ba960, CDECLCALL, uint32_t, Chain_Receive, (uint32_t on_chain, uint32_t src)) {
    Effect *effect;
    if (on_chain)
        effect = &CHAIN_STATE.links[CHAIN_STATE.count];
    else
        effect = &CHAIN_STATE.waiting[CHAIN_STATE.waiting_count];

    uint32_t ret = CALL(MemCopy, effect, src, 0x14);
    effect->cost_paid = 0;
    effect->flags &= ~0x1f;

    if (on_chain)
        CHAIN_STATE.count++;
    else
        CHAIN_STATE.waiting_count++;

    if (effect->place <= PLACE_FIELD && effect->part == 0)
        return CALL(Place_ChangeFlag, effect->player, effect->place, PLACE_FLAG_IN_USE, 1);
    return (ret & 0xffff0000) | effect->from;
}
