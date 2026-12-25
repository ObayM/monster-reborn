#include "../types/duel.h"
#include "../pixels.h"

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
