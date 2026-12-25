#include "../types/events.h"

/* of a place in the table's globals */
#define PLACE_OFFSET(player, place) ((place) * sizeof(Place) + (player) * sizeof(Player))
#define CARD_AT(player, place) (GAME_VAR(uint32_t, ADDR(Place_Card) + PLACE_OFFSET(player, place)) & 0xfff)

/* negates what already lies there: traps, spells or lasting cards */
GAME_FN(0x5872b0, CDECLCALL, uint16_t, Run_NegateOnTable, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint16_t id = effect->id;
    uint16_t from = effect->from;

    uint32_t stale = ORIG_STACK(uint32_t, 0x00);
    /* the card's id also goes into the saved edi slot on the stack */
    *(uint32_t *)((uint8_t *)guest_frame() + 0x14) = (stale & 0xffff0000u) | id;

    uint32_t player = from & 1u;
    uint32_t place = (from >> 1) & 0x1fu;
    if (CARD_AT(player, place) != id)
        return 0;

    switch (Ask_RunStep) {
    case 0x80:
        Ask_RunCount = 0;
        return 0x7f;

    case 0x7f:
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = 5;      /* the first spell and trap place */
        return 0x7e;

    case 0x7e: {    /* one place, on the other side first */
        uint32_t side = player;
        if (Ask_RunCount == 0)
            side = 1 - player;

        uint32_t row = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
        uint32_t card = CARD_AT(side & 1, row);
        if (card != 0 && (side != player || row != place)) {
            if (GAME_VAR(uint8_t, ADDR(Place_Flags) + PLACE_OFFSET(side & 1, row)) & 2) {    /* face up */
                uint32_t matches = 0;
                uint16_t kind = (uint16_t)CALL(Card_Kind, id);

                if (kind <= KIND_IMPERIAL_ORDER) {
                    if (kind == KIND_IMPERIAL_ORDER) {
                        uint16_t type = (uint16_t)CALL(Card_Type, card);
                        matches = type != TYPE_TRAP;
                    } else if (kind == KIND_JINZO || kind == KIND_SORCERER_OF_DARK_MAGIC) {
                        uint16_t type = (uint16_t)CALL(Card_Type, card);
                        matches = type == TYPE_TRAP;
                    }
                } else if (kind == KIND_THE_EMPERORS_HOLIDAY) {
                    matches = CALL(Card_IsLasting, side, row, card);
                }

                /* the card may have changed while asking */
                uint16_t kind_now = (uint16_t)CALL(Card_Kind, CARD_AT(side & 1, row));
                if (kind_now != KIND_SPIRITUALISM && matches != 0)
                    CALL(Event_Post, (side << 15) | EVENT_NEGATE_PLACE, row, 1, 0);
            }
        }
        return 0x7d;
    }

    case 0x7d: {    /* the next place, then the other side */
        uint8_t next = GAME_VAR(uint8_t, ADDR(Ask_CostStep)) + 1;
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = next;
        if (next <= PLACE_FIELD)
            return 0x7e;

        uint16_t count = Ask_RunCount * 0x100u + 0x100u;
        Ask_RunCount = count >> 8;
        return 0x78 + (count < 0x200u ? 7 : 0);
    }

    case 0x78: {    /* from now on as well */
        uint16_t kind = (uint16_t)CALL(Card_Kind, id);

        if (kind <= KIND_IMPERIAL_ORDER) {
            if (kind == KIND_IMPERIAL_ORDER) {
                CALL(Event_Post, ((uint32_t)effect->player << 15) | EVENT_NO_SPELLS, 1, 0, 0);
                return 0;
            }
            if (kind == KIND_JINZO || kind == KIND_SORCERER_OF_DARK_MAGIC) {
                CALL(Event_Post, ((uint32_t)effect->player << 15) | EVENT_NO_TRAPS, 1, 0, 0);
                return 0;
            }
        } else if (kind == KIND_THE_EMPERORS_HOLIDAY) {
            CALL(Event_Post, ((uint32_t)effect->player << 15) | EVENT_NO_EQUIPS, 1, 0, 0);
        }
        return 0;
    }

    default:
        return 0;
    }
}
