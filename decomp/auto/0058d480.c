#include "../types/events.h"

/* Solemn Judgment: negates the spell or trap it is used against, or the summon it answers */
GAME_FN(0x58d480, CDECLCALL, uint16_t, Run_SolemnJudgment, (Effect *effect, Effect *cause)) {
    if (effect->negated)
        return 0;

    if (cause) {
        uint32_t type = CALL(Card_Type, cause->id) & 0xffff;
        if (type >= TYPE_TRAP && type <= TYPE_SPELL) {
            uint32_t from = cause->from;
            CALL(Event_Post, (from << 15) | EVENT_NEGATE_PLACE, (from >> 1) & 0x1f, 1, 0);
            FIELD(uint8_t, cause, 4) |= 0x0e;   /* destroyed, negated, to the graveyard */
            return CALL(Place_DestroyNegated, effect, cause->player, cause->place) & 0xffff0000;
        }
    }

    if (effect->index >= 0x20 && effect->index <= 0x22) {
        uint32_t target = (uint16_t)effect->value;
        uint32_t player = (target >> 8) & 1;
        uint32_t place = (target >> 9) & 0xf;

        if (PLACE_OF(player, place)->card.id != 0) {
            CALL(Event_Post, ((target & 0xff01) << 7) | EVENT_NEGATE_PLACE, place, 1, 0);
            target = (uint16_t)effect->value;
            player = (target >> 8) & 1;
            place = (target >> 9) & 0xf;
            return CALL(Place_DestroyNegated, effect, player, place) & 0xffff0000;
        }
    }

    return 0;
}
