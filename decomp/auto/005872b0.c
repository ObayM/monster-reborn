#include "../types/duel.h"

/* negates what already lies there: traps, spells or lasting cards */
GAME_FN(0x5872b0, CDECLCALL, uint16_t, Run_NegateOnTable, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }

    uint16_t id = effect->id;
    uint16_t from = effect->from;

    uint32_t savedEdi = ORIG_STACK(uint32_t, 0x00);
    /* the card's id also goes into the saved edi slot on the stack */
    *(uint32_t *)((uint8_t *)guest_frame() + 0x14) = (savedEdi & 0xffff0000u) | (uint32_t)id;

    uint32_t player = (uint32_t)from & 1u;
    uint32_t place = ((uint32_t)from >> 1) & 0x1fu;

    uint32_t card_word = *(volatile uint32_t *)(uintptr_t)(ADDR(Place_Card) + place * 0x90u + player * 0xd44u);
    if ((card_word & 0xfffu) != (uint32_t)id) {
        return 0;
    }

    switch (Ask_RunStep) {
    case 0x78: {
        uint16_t kind = (uint16_t)CALL(Card_Kind, (uint32_t)id);

        if (kind < 0x483u) {
            if (kind == KIND_IMPERIAL_ORDER) {
                uint32_t event = ((uint32_t)(effect->from & 1u) << 15) | 0x1au;
                CALL(Event_Post, event, 1u, 0u, 0u);
                return 0;
            }
            if (kind == KIND_JINZO || kind == KIND_SORCERER_OF_DARK_MAGIC) {
                uint32_t event = ((uint32_t)(effect->from & 1u) << 15) | 0x19u;
                CALL(Event_Post, event, 1u, 0u, 0u);
                return 0;
            }
        } else if (kind == KIND_THE_EMPERORS_HOLIDAY) {
            uint32_t event = ((uint32_t)(effect->from & 1u) << 15) | 0x1bu;
            CALL(Event_Post, event, 1u, 0u, 0u);
        }
        return 0;
    }

    case 0x7d: {
        uint8_t row = (uint8_t)(GAME_VAR(uint8_t, ADDR(Ask_CostStep)) + 1u);
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = row;

        if (row < 0x0bu) {
            return 0x7eu;
        }

        /* the round counter is the upper half of Ask_RunStep */
        uint32_t count = (uint32_t)Ask_RunCount;
        uint16_t stepped = (uint16_t)(count * 0x100u + 0x100u);
        Ask_RunCount = (uint8_t)(stepped >> 8);
        return 0x78u + ((stepped < 0x200u) ? 7u : 0u);
    }

    case 0x7e: {
        uint32_t who = player;
        if (Ask_RunCount == 0) {
            who = 1u - player;
        }

        uint32_t side = who & 1u;
        uint32_t row = (uint32_t)GAME_VAR(uint8_t, ADDR(Ask_CostStep));
        uint32_t card_word = *(volatile uint32_t *)(uintptr_t)(ADDR(Place_Card) + row * 0x90u + side * 0xd44u);
        uint32_t other_id = card_word & 0xfffu;

        if (other_id != 0u && (who != player || row != place)) {
            uint8_t flags = *(volatile uint8_t *)(uintptr_t)(ADDR(Place_Flags) + row * 0x90u + side * 0xd44u);

            if ((flags & 2u) != 0) {
                uint32_t matches = 0;
                uint16_t kind = (uint16_t)CALL(Card_Kind, (uint32_t)id);

                if (kind < 0x483u) {
                    if (kind == KIND_IMPERIAL_ORDER) {
                        uint16_t type = (uint16_t)CALL(Card_Type, other_id);
                        matches = (type != TYPE_TRAP);
                    } else if (kind == KIND_JINZO || kind == KIND_SORCERER_OF_DARK_MAGIC) {
                        uint16_t type = (uint16_t)CALL(Card_Type, other_id);
                        matches = (type == TYPE_TRAP);
                    }
                } else if (kind == KIND_THE_EMPERORS_HOLIDAY) {
                    matches = CALL(Card_IsLasting, who, row, other_id);
                }

                /* the card may have changed while asking */
                uint32_t card_now = *(volatile uint32_t *)(uintptr_t)(ADDR(Place_Card) + row * 0x90u + side * 0xd44u);
                uint32_t current_id = card_now & 0xfffu;
                uint16_t current_kind = (uint16_t)CALL(Card_Kind, current_id);

                if (current_kind != KIND_SPIRITUALISM && matches != 0u) {
                    uint32_t event = (who << 15) | 0xb1u;
                    CALL(Event_Post, event, row, 1u, 0u);
                }
            }
        }
        return 0x7du;
    }

    case 0x7f:
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = 5;
        return 0x7eu;

    case 0x80:
        Ask_RunCount = 0;
        return 0x7fu;

    default:
        return 0;
    }
}
