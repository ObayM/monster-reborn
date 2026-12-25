#include "../types/events.h"

/* takes the card of a table place off the table: marks it as leaving, posts where it goes and lets the cards tied to it react */
GAME_FN(0x576b30, CDECLCALL, uint32_t, Place_SendCard,
        (uint32_t player, uint32_t slot, uint32_t dest, uint32_t how, uint32_t kind)) {
    uint32_t side = player & 1u;
    uint32_t card_offset = slot * 0x90u + side * 0xd44u;
    uint8_t *card = (uint8_t *)(ADDR(Place_Card) + card_offset);
    uint32_t card_id = FIELD(uint16_t, card, 0) & 0xfffu;
    uint32_t card_type = CALL(Card_Type, kind);

    if (((uint16_t)card_type == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, slot) != 0u) ||
        (dest != PLACE_GRAVE && dest != PLACE_BANISHED && (FIELD(uint8_t, card, 0x8c) & 4u) != 0u) ||
        card_id == 0u) {
        return 0u;
    }

    uint32_t mask = 1u << (((player << 4) + slot) & 31u);
    if ((Place_Leaving & mask) != 0u) {
        return 0u;
    }

    uint32_t not_face_down = (~how >> 3) & 1u;
    uint32_t how_bit1 = (how >> 1) & 1u;
    uint32_t not_token = 0u;

    /* a token sent to the graveyard vanishes instead, the events say which */
    if (dest == PLACE_GRAVE) {
        uint16_t card_kind = (uint16_t)CALL(Card_Kind, card_id);
        if (card_kind < KIND_INSECT_MONSTER_TOKEN) {
            not_token = 1u;
        } else {
            card_kind = (uint16_t)CALL(Card_Kind, card_id);
            not_token = (card_kind > KIND_SLIME_TOKEN) ? 1u : 0u;
        }
    }

    uint32_t card_val = FIELD(uint32_t, card, 0);
    uint32_t serial = ((((card_val >> 12) & 1u) + (((card_val >> 24) & 0x7fu) * 2u)) & 0xffu);

    if (dest == PLACE_GRAVE && (how & 0x10000u) != 0u) {
        dest = PLACE_BANISHED;
        not_token = 0u;
    }

    /* the card, where it lies and where it goes packed in one number, as the queue and trigger take it */
    uint32_t flags_word = FIELD(uint16_t, card, 6);
    uint32_t packed;
    packed = (not_face_down == 0u) ? 1u : 0u;
    packed = (packed << 4) | (dest & 0xfu);
    packed = (packed << 1) | ((how ^ player) & 1u);
    packed = (packed << 2) | (flags_word & 2u);
    packed = (packed << 1) | how_bit1;
    packed = (packed << 1) | (flags_word & 1u);
    packed = (packed << 4) | (slot & 0xfu);
    packed = (packed << 1) | side;
    packed <<= 8;
    serial = (serial & 0xff8080ffu) | packed;

    Place_Leaving |= mask;

    if ((how & 0x1000u) != 0u) {
        uint32_t number = ((player != 0u) ? 0x8000u : 0u) | EVENT_TRIBUTE;
        uint32_t arg = (not_token == 0u) ? 1u : 0u;
        CALL(Event_Post, number, slot, arg, 0u);
    } else if (how_bit1 != 0u) {
        uint32_t arg = (not_token != 0u) ? 1u : 0x10u;
        uint32_t number = ((player != 0u) ? 0x8000u : 0u) | EVENT_DESTROY;
        CALL(Event_Post, number, slot, arg, how);
    } else if ((int32_t)dest <= PLACE_FIELD) {
        uint32_t player_bit = (player != 0u) ? 0x8000u : 0u;
        uint32_t arg2;
        uint32_t arg3;

        CALL(Event_Post, player_bit | EVENT_CLEAR_LINKS, slot, 1u, 0u);

        uint32_t other_side = ((how & 0x20000u) != 0u) ? 1u : 0u;
        uint32_t player_low = player & 0xffu;
        arg2 = ((slot & 0xffu) << 8) | player_low;
        arg3 = ((dest & 0xffu) << 8) | ((other_side ^ player_low) & 0xffu);
        CALL(Event_Post, player_bit | EVENT_MOVE_TO_PLACE, arg2, arg3, 0u);
    } else {
        uint16_t card_kind = (uint16_t)CALL(Card_Kind, card_id);
        uint32_t is_token = 0u;

        if (card_kind >= KIND_INSECT_MONSTER_TOKEN) {
            card_kind = (uint16_t)CALL(Card_Kind, card_id);
            if (card_kind <= KIND_SLIME_TOKEN) {
                is_token = 1u;
            }
        }

        if (is_token != 0u) {
            uint32_t number = ((player != 0u) ? 0x8000u : 0u) | EVENT_DESTROY;
            CALL(Event_Post, number, slot, 1u, 0u);
        } else {
            uint32_t other_side = ((how & 0x20000u) != 0u) ? 1u : 0u;
            uint32_t owner = (FIELD(uint32_t, card, 0) >> 12) & 1u;
            uint32_t pile_player = other_side ^ owner;
            uint32_t pile = dest - 0xbu;
            uint32_t index = 0u;
            uint32_t code;
            uint32_t code_high;
            uint32_t packed_spot;
            uint32_t arg3;
            uint32_t arg2;

            if (pile <= 4u) {
                if (pile == 0u) {
                    uint32_t pile_side = pile_player & 1u;
                    code = 0x351u * pile_side;
                    index = *(uint8_t *)(ADDR(Player_HandCount) + pile_side * 0xd44u);
                } else if (pile == 2u) {
                    code = pile;
                    index = 0u;
                } else {
                    code = pile;
                    index = 1u;
                }
            } else {
                code = pile;
                index = 0u;
            }

            code_high = code & 0xffff0000u;
            packed_spot = ((index & 0xffu) << 7) | code_high | (dest & 0x7fu);
            arg3 = (packed_spot << 1) | (pile_player & 1u);
            arg2 = (((code_high | (slot & 0x7fu)) << 1) | (arg3 & 0xffff0000u) | (player & 1u));
            CALL(Event_Post, EVENT_MOVE_PLACE_CARD, arg2, arg3, how);
        }
    }

    if (not_token != 0u) {
        uint32_t owner = (FIELD(uint32_t, card, 0) >> 12) & 1u;
        CALL(Field_CountCoffinSeller, owner, 1u);
    }

    if ((int32_t)dest > PLACE_FIELD) {
        uint16_t card_kind;

        CALL(Card_QueueLeftField, serial, card);

        card_kind = (uint16_t)CALL(Card_Kind, card_id);
        if (card_kind < KIND_INSECT_MONSTER_TOKEN) {
            CALL(Trigger_Post, (uint32_t)(Duel_Phase & 1u), 0x1cu, serial);
        } else {
            card_kind = (uint16_t)CALL(Card_Kind, card_id);
            if (card_kind > KIND_SLIME_TOKEN) {
                CALL(Trigger_Post, (uint32_t)(Duel_Phase & 1u), 0x1cu, serial);
            }
        }
    }

    CALL(Place_DestroyDependents, card, player, slot, how);
    return 1u;
}
