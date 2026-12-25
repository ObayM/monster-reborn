#include "../types/duel.h"

/* Special summons the monster in its targets back from the graveyard */
GAME_FN(0x58e4e0, CDECLCALL, uint16_t, Run_Chimera, (Effect *effect, uint32_t trigger)) {
    if (effect->negated)
        return 0;
    if (Ask_RunStep != KIND_ASSAULT_MERCENARY)
        return 0;
    uint32_t can = CALL(Effect_CanActivate, effect, trigger, 0);
    if (can == 0)
        return 0;
    if (effect->target_count != 2)
        return can & 0xffff0000u;

    Card card;
    card.word = effect->targets[0] | (uint32_t)effect->targets[1] << 16;
    uint32_t *slot = (uint32_t *)(guest_frame() + 8); /* the card word goes where the original can pass its address */
    *slot = card.word;
    if (CALL(Grave_FindCard, card.owner, slot) != 0) {
        uint32_t r = CALL(Summon_SpecialAsk, effect->player, slot, 1, KIND_JUDGE_MAN, KIND_FLAME_SWORDSMAN, card.owner);
        return (r & 0xffff0000u) | KIND_KING_OF_THE_BEASTS;
    }
    return KIND_KING_OF_THE_BEASTS;
}
