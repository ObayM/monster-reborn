#include "../types/duel.h"

/* the computer only looks at the opponent's side */
GAME_FN(0x593970, CDECLCALL, uint32_t, Ask_OpponentsMonster, (Effect *effect, Effect *cause)) {
    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;

    if (kind == KIND_BLIZZARD_DRAGON || kind == KIND_SPELLBINDING_CIRCLE ||
        kind == KIND_DARK_EYES_ILLUSIONIST || kind == KIND_RELINQUISHED ||
        kind == KIND_THOUSAND_EYES_RESTRICT) {
        if (PLACE_OF(effect->player, effect->place)->card.id == 0)
            return 1;
    }

    if (IS_COMPUTER(effect->player))
        return CALL(Cpu_AskTarget, effect, cause, 0x5e);
    return CALL(Ask_PickTarget, effect, cause);
}
