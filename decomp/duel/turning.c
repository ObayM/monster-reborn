/* Turning cards over, changing position or controller */
#include "../types/events.h"
#include "../pixels.h"

/* Turns a card over, taking its kind from where the pointer points */
GAME_FN(0x574f40, CDECLCALL, uint32_t, Place_TurnOverBy, (uint16_t *kind, uint32_t player, uint32_t place, uint32_t how)) {
    return CALL(Place_TurnOver, player, place, how, (uint32_t)*kind);
}

/* Turns the card in a place over, queueing its flip effect if it has one and may run now */
GAME_FN(0x574f70, CDECLCALL, void, Place_TurnOver,
        (uint32_t player, uint32_t place, uint32_t activate_effect, uint32_t kind))
{
    Place *spot = PLACE_OF(player, place);
    uint32_t card = spot->card.id;
    uint32_t may_flip = 0;
    uint32_t effect;
    uint32_t lying;
    uint32_t serial;
    uint16_t target;

    if ((CALL(Card_Type, kind) & 0xffffu) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return;
    if (card == 0)
        return;

    effect = (((place & 0x1fu) | (player << 15) | 0x1620u) << 16) | card;

    /* how the card lies for the queued effect: player, place, face down, defense */
    lying = ((uint32_t)!spot->face_up << 1) | spot->defense;
    lying = ((lying << 4) | (place & 0xfu)) & 0xffu;
    lying = ((lying << 1) | (player & 1u)) & 0xffu;

    target = (uint16_t)((lying << 8) | (player & 0x80ffu));
    serial = Card_Serial(spot->card.word) & 0xffu;
    target = (uint16_t)(target ^ (uint16_t)(serial ^ (target & 0xffu)));

    if ((int32_t)place < 5 && CALL(Card_HasFlipEffect, card, 0) != 0 &&
        CALL(Effect_CanQueue, effect, target & 0xffu, 0) != 0)
        may_flip = 1;

    CALL(Event_Post, EVENT_OF(player, EVENT_TURN_OVER), place, !spot->face_up, kind == 0 && may_flip);

    if ((int32_t)place >= 5)
        return;

    if (!spot->face_up) {
        if (activate_effect == 0 || may_flip == 0)
            return;
        CALL(Effect_Queue, effect, target & 0xffu, target);
    } else {
        CALL(Trigger_Post, Duel_Phase & 1u, 8u, target);
    }
}

/* turns a card up, or down again, without setting anything off */
GAME_FN(0x575160, CDECLCALL, uint32_t, Place_Reveal, (uint32_t player, uint32_t place, uint32_t how)) {
    return CALL(Event_Post, EVENT_OF(player, EVENT_TURN_OVER), place, how, 0x100);
}

GAME_FN(0x575190, CDECLCALL, uint32_t, Monster_SwitchPositionBy,
        (uint32_t side, int32_t idx, uint32_t face_up, uint32_t allow_flip, uint32_t kind)) {
    if ((uint16_t)CALL(Card_Type, kind) == TYPE_SPELL && CALL(Monster_IgnoresSpells, side, idx) != 0) {
        return 0;
    }
    return CALL(Monster_SwitchPosition, side, idx, face_up, allow_flip, 0);
}

/* switches a monster's position, taking the card's kind from the effect on the chain */
GAME_FN(0x5751e0, CDECLCALL, uint32_t, Effect_SwitchPosition,
        (Effect *effect, uint32_t side, int32_t idx, uint32_t face_up, uint32_t allow_flip)) {
    return CALL(Monster_SwitchPositionBy, side, idx, face_up, allow_flip, effect->id);
}

/* Switches a monster between its battle positions and posts the switch as an event */
GAME_FN(0x575210, CDECLCALL, uint32_t, Monster_SwitchPosition,
        (uint32_t player, uint32_t place, uint32_t turn_over, uint32_t check_flip, uint32_t lock)) {
    uint8_t *table = &GAME_VAR(uint8_t, ADDR(Place_Card));
    uint32_t offset = place * 0x90u + (player & 1u) * 0xd44u;
    uint16_t card_low = FIELD(uint16_t, table, offset);
    uint32_t card_id = (uint32_t)card_low & 0xfffu;

    if ((int32_t)place >= 5) {
        return 0;
    }
    if (card_id == 0) {
        return 0;
    }

    uint16_t position_flags = FIELD(uint16_t, table, offset + 6u);
    uint32_t not_defense = (~(uint32_t)position_flags) & 1u;
    uint32_t face_up = ((uint32_t)position_flags >> 1) & 1u;

    /* where the card will lie afterwards: player, place, defense, face up */
    uint32_t after = ((((face_up ^ (turn_over & 0xffu)) & 1u) << 1) | not_defense);
    after = (after << 4) | (place & 0xfu);
    after = ((after & 0xffu) << 1) | (player & 1u);

    uint16_t new_spot = (uint16_t)((after << 8) | (place & 0x80ffu));

    uint32_t card = FIELD(uint32_t, table, offset);
    uint32_t serial = (((card >> 12) & 1u) + (((card >> 24) & 0x7fu) * 2u));
    serial ^= (uint32_t)(place & 0xffu);
    serial &= 0xffu;

    uint16_t target_spot = (uint16_t)(new_spot ^ (uint16_t)serial);

    CALL(Event_Post, ((player != 0) ? 0x8000u : 0u) | 0x7fu, place, turn_over, lock);

    if (lock != 0) {
        CALL(Place_ChangeFlag, player, place, PLACE_FLAG_POSITION_LOCKED, 1);
    }

    /* the card ends up face up: the monsters that answer to that queue their effects */
    if ((turn_over == 0 && face_up != 0) || (turn_over != 0 && face_up == 0)) {
        int queue_it = 0;

        if (not_defense == 0) {
            uint32_t kind = CALL(Card_Kind, card_id);
            if ((uint16_t)kind == KIND_CRASS_CLOWN) {
                queue_it = 1;
            }
        } else {
            uint32_t kind = CALL(Card_Kind, card_id) & 0xffffu;
            if (kind == KIND_DREAM_CLOWN || kind == KIND_TAINTED_WISDOM || kind == KIND_YADO_KARU) {
                queue_it = 1;
            }
        }

        if (queue_it) {
            uint32_t queued = ((((place & 0x1fu) | (player << 15)) | 0x1420u) << 16) | card_id;
            CALL(Effect_Queue, queued, (uint32_t)(target_spot & 0xffu), (uint32_t)target_spot);
        }
    }

    if (check_flip != 0) {
        if (turn_over == 0) {
            return 1;
        }
        if (face_up == 0) {
            if (CALL(Card_HasFlipEffect, card_id, 0) != 0) {
                if (CALL(Field_CountActiveBoth, KIND_HARPIE_LADY_2) == 0) {
                    uint32_t queued = ((((place & 0x1fu) | (player << 15)) | 0x1420u) << 16) | card_id;
                    CALL(Effect_Queue, queued, (uint32_t)(target_spot & 0xffu), (uint32_t)target_spot);
                }
            }
        }
    }

    if (turn_over != 0 && face_up != 0) {
        uint32_t turn_player = (uint32_t)(Duel_Phase & 1u);
        CALL(Trigger_Post, turn_player, 8u, (uint32_t)target_spot);
    }

    return 1;
}

/* to defense position only while Light of Intervention is there */
GAME_FN(0x5754a0, CDECLCALL, void, Monster_TurnFaceDownBy, (uint32_t side, int32_t index, uint32_t kind)) {
    uint32_t lights = CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION);
    uint32_t type = CALL(Card_Type, kind);
    int32_t no_lights = (lights == 0);
    uint32_t offset;

    if ((uint16_t)type == TYPE_SPELL && CALL(Monster_IgnoresSpells, side, index) != 0)
        return;

    offset = (side & 1) * 0xd44 + (uint32_t)index * 0x90;

    if (no_lights) {
        uint16_t flags = *(uint16_t *)(ADDR(Place_Flags) + offset);
        if (flags & 2) {
            if (flags & 1) {
                CALL(Place_TurnOver, side, index, 0, kind);
                return;
            }
            CALL(Monster_SwitchPositionBy, side, index, 1, 0, kind);
            return;
        }
    }

    if ((*(uint8_t *)(ADDR(Place_Flags) + offset) & 1) == 0) {
        CALL(Monster_SwitchPositionBy, side, index, 0, 0, kind);
    }
}

/* Ameba, Griggle and Ekibyo Drakmord */
GAME_FN(0x575570, CDECLCALL, void, Monster_ControlChanged, (uint32_t from, uint32_t to)) {
    uint32_t from_player = from & 0xff;
    uint32_t from_place = (from >> 8) & 0xff;
    uint32_t to_player = to & 0xff;
    uint32_t to_place = (to >> 8) & 0xff;

    if (from_player == to_player) return;

    Place *place = PLACE_OF(from_player, from_place);
    if (!place->face_up) return;

    /* Ekibyo Drakmord: the monster it held changed hands, count its mark down */
    if (place->link_count != 0) {
        int32_t i = 0;
        do {
            uint32_t equip_player = place->link_from[i] & 0xff;
            uint32_t equip_place = place->link_from[i] >> 8 & 0xff;
            if (place->links[i].type == LINK_EQUIP) {
                Place *equip = PLACE_OF(equip_player, equip_place);
                if ((uint16_t)CALL(Card_Kind, equip->card.id) == KIND_EKIBYO_DRAKMORD)
                    CALL(Event_Post, EVENT_OF(equip_player, EVENT_SET_COUNTER), equip_place, 0, 0);
            }
        } while (++i < (int32_t)place->link_count);
    }

    uint32_t kind = (uint16_t)CALL(Card_Kind, place->card.id);
    if (kind == KIND_AMEBA) {
        if (to_place >= 5) return;
        if (!place->ready) return;
        CALL(Event_ShowEffect, to_player, place->card.id, to_place);
        CALL(Player_TakeDamage, to_player, 2000);
        CALL(Event_Post, EVENT_OF(to_player, EVENT_SET_EFFECT_READY), to_place, 0, 0);
    } else if (kind == KIND_GRIGGLE) {
        if (to_place >= 5) return;
        if (!place->ready) return;
        CALL(Event_ShowEffect, to_player, place->card.id, to_place);
        CALL(Player_GainLife, from_player, 3000);
        CALL(Event_Post, EVENT_OF(to_player, EVENT_SET_EFFECT_READY), to_place, 0, 0);
    }
}
