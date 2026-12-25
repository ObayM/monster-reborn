#include "../types/events.h"

/* the battle effects that trigger once the damage is worked out: first the attacker's card, then the defender's */
GAME_FN(0x5a2d60, CDECLCALL, uint32_t, BattleStep_FlipEffects, (uint32_t attacker)) {
    uint32_t state = Battle_State;
    uint32_t defender = (state >> 1) & 1;

    if ((state & 4) != 0)       /* a direct attack has no flip effects */
        return 1;

    uint32_t offset = attacker << 4;
    uint32_t other_fighter = ADDR(Fighter1_Flags) - offset;

    /* the attacker's card */
    {
        uint16_t flags = GAME_VAR(uint16_t, ADDR(Battle_Fighters) + offset);
        uint16_t card = GAME_VAR(uint16_t, ADDR(Fighter_Card) + offset);

        if (CALL(Card_IsProhibited, card, flags >> 8) == 0) {
            state = Battle_State;
            card = GAME_VAR(uint16_t, ADDR(Fighter_Card) + offset);
            uint32_t desc = (((state & 0x700) | (attacker << 23) | 0x282000) << 8) | card;
            uint32_t id = CALL(Card_Kind, card) & 0xffff;

            if (id <= KIND_SWORDSMAN_FROM_A_FOREIGN_LAND) {
                if (id == KIND_SWORDSMAN_FROM_A_FOREIGN_LAND || id == KIND_CYBER_DRAGON_ZWEI) {
                    state = Battle_State;
                    card = GAME_VAR(uint16_t, ADDR(Fighter_Card) + offset);
                    CALL(Event_ShowEffect, attacker, card, (state >> 8) & 7);
                    state = Battle_State;
                    CALL(Event_Post, EVENT_OF(defender, EVENT_SET_TURNS_LEFT), (state >> 11) & 7, 5, 0);
                } else if (id == KIND_DD_WARRIOR_LADY) {
                    CALL(Effect_Queue, desc, GAME_VAR(uint8_t, ADDR(Fighter_Card) + offset - 1), 0);
                }
            } else if (id == KIND_ZOMBYRA_THE_DARK) {
                if ((GAME_VAR(uint8_t, other_fighter) & 0x10) != 0) {   /* bit 4: the defender's fighter is gone */
                    state = Battle_State;
                    uint32_t place = (state >> 8) & 7;
                    uint32_t place_card = ADDR(Place_Card) + place * 0x90 + (attacker & 1) * 0xd44;
                    if ((GAME_VAR(uint32_t, place_card) & 0xfff) != 0) {
                        card = GAME_VAR(uint16_t, ADDR(Fighter_Card) + offset);
                        CALL(Event_ShowEffect, attacker, card, place);
                        uint32_t spot = ((Battle_Places & 7) << 8) | (attacker & 0xff);
                        uint32_t linked_card = CALL(Card_FromKind, KIND_ZOMBYRA_THE_DARK);
                        CALL(Event_AddLink, attacker, linked_card, spot, LINK_LASTING_MARK);
                    }
                }
            }
        }
    }

    /* the defender's card */
    {
        uint16_t flags = GAME_VAR(uint16_t, other_fighter);
        uint16_t card = GAME_VAR(uint16_t, other_fighter + 2);

        if (CALL(Card_IsProhibited, card, flags >> 8) != 0)
            return 1;

        state = Battle_State;
        card = GAME_VAR(uint16_t, other_fighter + 2);
        uint32_t desc = (((state & 0x3800) | (defender << 26) | 0x1410000) << 5) | card;
        uint32_t id = CALL(Card_Kind, card) & 0xffff;

        if (id > KIND_HARPIE_LADY_3) {
            if (id == KIND_WALL_OF_ILLUSION) {
                CALL(Effect_Queue, desc, GAME_VAR(uint8_t, other_fighter + 1), 0);
            } else if (id == KIND_ZOMBYRA_THE_DARK) {
                if ((GAME_VAR(uint8_t, ADDR(Battle_Fighters) + offset) & 0x10) != 0) {  /* the attacker's fighter is gone */
                    state = Battle_State;
                    uint32_t place = (state >> 11) & 7;
                    uint32_t place_card = ADDR(Place_Card) + place * 0x90 + (defender & 1) * 0xd44;
                    if ((GAME_VAR(uint32_t, place_card) & 0xfff) != 0) {
                        card = GAME_VAR(uint16_t, other_fighter + 2);
                        CALL(Event_ShowEffect, defender, card, place);
                        state = Battle_State;
                        uint32_t spot = (((state >> 11) & 7) << 8) | (defender & 0xff);
                        uint32_t linked_card = CALL(Card_FromKind, KIND_ZOMBYRA_THE_DARK);
                        CALL(Event_AddLink, defender, linked_card, spot, LINK_LASTING_MARK);
                    }
                }
            }
        } else if (id == KIND_HARPIE_LADY_3) {
            state = Battle_State;
            if ((CALL(Monster_Race, attacker, (state >> 8) & 7) & 0xffff) != 2) {
                card = GAME_VAR(uint16_t, other_fighter + 2);
                CALL(Event_ShowEffect, defender, card, (state >> 11) & 7);
                state = Battle_State;
                card = GAME_VAR(uint16_t, other_fighter + 2);
                uint32_t spot = (((state >> 8) & 7) << 8) | (state & 1);
                CALL(Event_AddLink, state & 1, card, spot, (2 << 4) | LINK_MARK);
            }
        } else if (id == KIND_DD_WARRIOR_LADY) {
            CALL(Effect_Queue, desc, GAME_VAR(uint8_t, other_fighter + 1), 0);
        } else if (id == KIND_STEEL_SCORPION) {
            state = Battle_State;
            if ((CALL(Monster_Race, attacker, (state >> 8) & 7) & 0xffff) != 7) {
                state = Battle_State;
                card = GAME_VAR(uint16_t, other_fighter + 2);
                CALL(Event_ShowEffect, defender, card, (state >> 11) & 7);
                CALL(Event_Post, EVENT_OF(attacker, EVENT_SET_TURNS_LEFT), Battle_Places & 7, 3, 0);
            }
        }

        /* the monster the defender flipped up this fight */
        uint16_t flipped_card = Battle_FlippedCard;

        if (flipped_card != 0 && CALL(Card_HasFlipEffect, flipped_card, 1) != 0) {
            flags = GAME_VAR(uint16_t, other_fighter);
            uint8_t low_byte = flags & 0xff;
            uint8_t high_byte = flags >> 8;
            uint8_t marked = (uint8_t)(((low_byte & 0x2e) | (defender & 1)) | 0x40);
            uint32_t value = ((uint32_t)marked << 8) | high_byte;

            value |= attacker & 0xc000;
            value &= 0xffff;

            if (CALL(Effect_CanQueue, desc, value & 0xff, value) != 0) {
                flipped_card = Battle_FlippedCard;
                uint32_t kind = CALL(Card_Kind, flipped_card);
                CALL(Event_Post, EVENT_OF(defender, EVENT_FLIP_VOICE), kind, 1, 0);
                CALL(Effect_Queue, desc, GAME_VAR(uint8_t, other_fighter + 1), value);
            }
        }
    }

    return 1;
}
