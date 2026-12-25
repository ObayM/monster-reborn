#include "../types/events.h"

/* Dark Spirit of the Silent: the attack is run again, possibly with the target's position switched */
GAME_FN(0x58dcc0, CDECLCALL, uint32_t, Run_DarkSpiritOfTheSilent, (Effect *effect)) {
    uint32_t step = Ask_RunStep;

    if (step == 0x7f)
        return CALL(Question_FinishFight, 0) & 0xffff0000;
    if (step != 0x80)
        return (step - 0x80) & 0xffff0000;

    if (effect->negated)
        return 0;

    uint32_t duel_flags = DUEL.flags;
    if ((duel_flags >> DUEL_FLAG_IN_DAMAGE & 1) != 0 || (duel_flags >> DUEL_FLAG_ATTACK_DECLARED & 1) == 0)
        return 0;

    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
        return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t target_player = target & 0xff;
    uint32_t target_place = (target >> 8) & 0xff;
    Place *target_at = PLACE_OF(target_player, target_place);

    if (!target_at->face_up)
        return 0;
    if (target_at->card.id == 0)
        return 0;

    CALL(Event_Post,
         EVENT_OF(FIELD(uint8_t, effect, 0x10) != 0, EVENT_MARK_ATTACKED),
         FIELD(uint8_t, effect, 0x11), 1, 0);
    CALL(Duel_ChangeFlag, DUEL_FLAG_ATTACK_DECLARED, 0);

    if (target_at->defense)
        CALL(Effect_SwitchPosition, effect, target_player, target_place, 0, 0);

    uint16_t attack_target = FIELD(uint16_t, effect, 0x12);
    uint32_t posted;
    if (attack_target >> 8 >= 5) {
        posted = CALL(Event_Post,
                      EVENT_OF(target_player != 0, EVENT_ATTACK_DIRECTLY),
                      target_place, 1, 0);
    } else {
        posted = CALL(Event_Post,
                      EVENT_OF(target_player != 0, EVENT_ATTACK),
                      target_place, attack_target >> 8, (attack_target & 0xff) + 1);
    }
    return (posted & 0xffff0000) | 0x7f;
}
