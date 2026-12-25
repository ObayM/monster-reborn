#include "../types/events.h"

/* Crush Card Virus: the other player's hand and monsters with 1500 or more attack are destroyed,
 * and a mark keeps it working on what is drawn for a few turns */
GAME_FN(0x5865c0, CDECLCALL, uint16_t, Run_CrushCard, (Effect *effect)) {
    uint32_t target = 1 - effect->player;
    if (effect->negated) {
        return 0;
    }
    /* the question's step in the low byte, how many cards are done in the high one */
    uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));

    switch (state & 0xff) {
    case 0x7e: {
        /* how long the mark lasts, a random bit decides between 4 and 5 turns */
        uint32_t turns = (((uint8_t)~effect->from ^ GAME_VAR(uint8_t, 0xa577fa)) & 1) + 4;
        CALL(Player_AddMark, target, effect->id, (turns << 4) | LINK_MARK);
        return 0;
    }
    case 0x7f: {
        uint32_t index = state >> 8;
        if (index >= PLAYERS[target].hand_count) {
            return 0x7e;
        }
        uint32_t card = PLAYERS[target].hand[index].id;
        CALL(Event_ShowFlip, target, card);
        state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        uint32_t kind = CALL(Card_Kind, card);
        CALL(Event_Post, EVENT_OF(target, EVENT_SHOW_HAND_CARD), kind, state >> 8, 0);
        if ((uint16_t)CALL(Card_Type, card) < TYPE_TRAP && (uint16_t)CALL(Card_Attack, card) >= 1500) {
            state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
            uint32_t spot = CALL(Card_At, target, PLACE_HAND, state >> 8);
            state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
            CALL(Hand_DestroyCard, target, state >> 8, spot, 1);
            return 0x7f;
        }
        state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)(((state & 0xff00) + 0x100) ^ (state & 0xff));
        return 0x7f;
    }
    case 0x80:
        for (uint32_t zone = 0; zone < 5; zone++) {
            Place *place = PLACE_OF(target, zone);
            uint32_t card = place->card.id;
            if (card == 0) {
                continue;
            }
            uint32_t face_up = place->face_up;
            CALL(Event_Post, EVENT_OF(effect->player, EVENT_LOOK_AT_CARD), target, zone << 8, 0);
            if (!face_up) {
                CALL(Place_Reveal, target, zone, 1);
                CALL(Event_ShowFlip, target, card);
                CALL(Event_Post, EVENT_OF(target, EVENT_WAIT), 30, 0, 0);
                if ((uint16_t)CALL(Card_Attack, card) < 1500) {
                    CALL(Place_Reveal, target, zone, 0);
                } else {
                    CALL(Place_DestroyBy, effect, target, zone);
                }
            } else if ((int32_t)CALL(Monster_Attack, target, zone) >= 1500) {
                CALL(Place_DestroyBy, effect, target, zone);
            }
        }
        state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = state & 0xff;
        return 0x7f;
    }
    return 0;
}
