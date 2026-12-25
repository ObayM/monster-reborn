#include "../types/events.h"

/* Jam Defender: lets an attack be aimed at another monster instead */
GAME_FN(0x58dbd0, CDECLCALL, uint16_t, Run_JamDefender, (Effect *effect)) {
    uint32_t step = Ask_RunStep;

    if (step == 0x7f) {
        CALL(Question_FinishFight, 1);
        return 0;
    }
    if (step != 0x80)
        return 0;

    if (effect->negated)
        return 0;

    Place *card_at = PLACE_OF(effect->player, effect->place);
    if (card_at->card.id != effect->id)
        return 0;

    uint32_t duel_flags = DUEL.flags;
    if ((duel_flags >> DUEL_FLAG_IN_DAMAGE & 1) != 0 || (duel_flags >> DUEL_FLAG_ATTACK_DECLARED & 1) == 0)
        return 0;

    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
        return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint64_t picked = CALL64(Target_JamDefender, effect, target);
    if ((uint32_t)picked == 0)
        return 0;

    CALL(Event_Post,
         EVENT_OF(FIELD(uint8_t, effect, 0x10) != 0, EVENT_ATTACK),
         FIELD(uint8_t, effect, 0x11),
         ((uint32_t)(picked >> 32) & 0xffff0000) | ((target >> 8) & 0xff),
         ((uint32_t)picked & 0xffff0000) | ((target & 0xff) + 1));
    return 0x7f;
}
