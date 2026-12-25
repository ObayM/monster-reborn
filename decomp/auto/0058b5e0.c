#include "../types/events.h"

/* the card being played, who uses it, and a flag that makes the whole check idle */
typedef struct {
    uint16_t id;        /* 0x00 */
    uint16_t player;    /* 0x02 */
    uint8_t flags;      /* 0x04 */
} CardCheckArg_58b5e0;
_Static_assert(offsetof(CardCheckArg_58b5e0, id) == 0 &&
               offsetof(CardCheckArg_58b5e0, player) == 2 &&
               offsetof(CardCheckArg_58b5e0, flags) == 4, "CardCheckArg_58b5e0");

/* equips, field spells, lasting spells or lasting traps: against the god cards sets the matching
 * today-flag, otherwise negates every fitting face-up card on the table */
GAME_FN(0x58b5e0, CDECLCALL, uint16_t, Run_NegateByIcon, (CardCheckArg_58b5e0 *param)) {
    if (param->flags & 4) return 0;

    uint8_t step = Ask_RunStep;
    if (step == 0x7f) {
        uint32_t t = (CALL(Card_Kind, param->id) & 0xffff) - KIND_ARMORED_GLASS;
        if (t <= 3) {
            uint32_t number;
            switch (t) {
            case 0: number = EVENT_NO_EQUIPS_TODAY; break;
            case 1: number = EVENT_NO_FIELD_SPELLS_TODAY; break;
            case 2: number = EVENT_NO_LASTING_SPELLS_TODAY; break;
            default: number = EVENT_NO_LASTING_TRAPS_TODAY; break;
            }
            CALL(Event_Post, EVENT_OF(param->player & 1, number), 1u, 0u, 0u);
        }
        return 0;
    }
    if (step != 0x80) return 0;

    for (uint32_t i = 0; i < 2; i++) {
        uint32_t player = i == 0 ? 1 - (param->player & 1) : param->player & 1;
        for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            Place *spot = PLACE_OF(player, place);
            uint32_t card_id = spot->card.id;
            if (card_id == 0 || !spot->face_up) continue;

            uint32_t t = (CALL(Card_Kind, param->id) & 0xffff) - KIND_ARMORED_GLASS;
            if (t > 3) continue;

            int match = 0;
            switch (t) {
            case 0:     /* equips, and monsters of any kind */
                match = (uint16_t)CALL(Card_SpellIcon, card_id) == 3 ||
                        (uint16_t)CALL(Card_Type, card_id) < TYPE_TRAP;
                break;
            case 1:     /* field spells */
                match = (uint16_t)CALL(Card_SpellIcon, card_id) == 2 &&
                        (uint16_t)CALL(Card_Type, card_id) == TYPE_SPELL;
                break;
            case 2:     /* lasting spells */
                match = (uint16_t)CALL(Card_SpellIcon, card_id) == 4 &&
                        (uint16_t)CALL(Card_Type, card_id) == TYPE_SPELL;
                break;
            default:    /* lasting traps */
                match = (uint16_t)CALL(Card_SpellIcon, card_id) == 4 &&
                        (uint16_t)CALL(Card_Type, card_id) == TYPE_TRAP;
                break;
            }
            if (match) CALL(Event_Post, EVENT_OF(player, EVENT_NEGATE_PLACE), place, 1u, 0u);
        }
    }
    return 0x7f;
}
