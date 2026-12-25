#include "../types/events.h"

GAME_FN(0x5912f0, CDECLCALL, uint16_t, Run_BaitDoll, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) {
        return 0;
    }

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t target_player = target & 0xff;
    uint32_t target_place_no = (target >> 8) & 0xff;
    uint32_t target_offset = 0x90u * target_place_no + 0xd44u * (target_player & 1);
    *(uint32_t *)((uint8_t *)guest_frame() + 0xc) = target_offset;

    Place *target_place = PLACE_OF(target_player, target_place_no);
    uint32_t card = target_place->card.id;
    if (card != 0 && !target_place->face_up) {
        CALL(Place_TurnOverBy, effect, target_player, target_place_no, 0);
        CALL(Event_ShowFlip, target_player, card);

        uint32_t ev1 = EVENT_OF(effect->player, EVENT_WAIT);
        CALL(Event_Post, ev1, 15, 0, 0);

        uint32_t card_type = (uint16_t)CALL(Card_Type, card);
        if (card_type == TYPE_TRAP && (effect->flags & 0x10) == 0) {
            uint32_t card16 = card & 0xffff;
            *(uint32_t *)((uint8_t *)guest_frame() + 4) = card16;
            if (CALL(Place_CanUseSet, target_player, target_place_no, card16) == 0) {
                CALL(Place_DestroyBy, effect, target_player, target_place_no);
            } else {
                CALL(Event_ShowEffect, target_player, card, target_place_no);
                uint32_t card_word = target_place->card.word;
                uint32_t serial = Card_Serial(card_word);
                uint32_t queue_args = (((target_place_no & 0x1f) | (target_player << 15)) << 16) | card16;
                CALL(Effect_QueueAlways, queue_args, serial);
            }
        } else {
            CALL(Place_TurnOverBy, effect, target_player, target_place_no, 0);
        }
    }

    uint16_t from = effect->from;
    uint32_t from_player = from & 1;
    uint32_t from_place_no = (from >> 1) & 0x1f;
    Place *from_place = PLACE_OF(from_player, from_place_no);
    Card from_card = from_place->card;
    if (from_card.id != 0) {
        CALL(Place_ReturnToDeckBy, effect, from_player, from_place_no);
        uint32_t ev2 = EVENT_OF(from_card.owner, EVENT_SHUFFLE_DECK);
        CALL(Event_Post, ev2, 1, 0, 0);
    }
    return 0;
}
