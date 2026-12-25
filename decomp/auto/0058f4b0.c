#include "../types/events.h"

/* Magic Drain: the other player may discard a spell card to stop it */
GAME_FN(0x58f4b0, CDECLCALL, uint32_t, Run_MagicDrain, (Effect *effect, Effect *cause))
{
    if (effect->negated)
        return 0;

    uint32_t step = Ask_RunStep;
    if (step == 0x7e) {
        if (!cause)
            return 0;
        uint32_t type = CALL(Card_Type, cause->id);
        if ((type & 0xffff) != TYPE_SPELL)
            return type & 0xffff0000;
        uint16_t from = cause->from;
        FIELD(uint8_t, cause, 4) |= 0x0e;   /* destroyed, negated, to_grave */
        CALL(Event_Post, ((type & 0xffff0000) | from) << 15 | EVENT_NEGATE_PLACE, (from >> 1) & 0x1f, 1, 0);
        return CALL(Place_DestroyNegated, effect, cause->from & 1, (cause->from >> 1) & 0x1f) & 0xffff0000;
    }
    if (step == 0x7f) {
        if (Question_Result == 0)
            return 0x7e;
        return CALL(Question_DiscardCost, 1 - effect->player, 1, 0, 1) & 0xffff0000;
    }
    if (step == 0x80) {
        uint32_t active = CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE);
        if (active != 0)
            return (active & 0xffff0000) | 0x7e;
        if (CALL(Hand_HasEnough, 1 - effect->player, 1, 0, 0, 1) == 0)
            return 0x7e;
        return (CALL(Question_YesNo, 1 - effect->player, KIND_MAGIC_DRAIN) & 0xffff0000) | 0x7f;
    }
    return (step - 0x80) & 0xffff0000;
}
