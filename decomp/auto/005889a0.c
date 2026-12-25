#include "../types/cursor.h"
#include "../types/events.h"

GAME_FN(0x5889a0, CDECLCALL, uint16_t, Run_InexperiencedSpy, (Effect *effect)) {
    if (effect->negated)
        return 0;
    if (((TARGET_PLAYER(effect->targets[0]) ^ effect->player) & 1) == 0)
        return 0;
    if (PLAYER_OF(1 - effect->player)->hand_count == 0)
        return 0;
    uint32_t step = Ask_RunStep;
    if (step == 0x7f) {
        if (CALL(Pick_ClickedOn, PICK_HAND << 16) == 0)
            return 0x7f;
        uint32_t r = CALL(Pick_IsConfirmed);
        if (r == 0)
            return 0x7f;
        uint32_t up = r & 0xFFFF0000;
        uint32_t event = up | ((uint32_t)effect->player << 15) | EVENT_LOOK_AT_CARD;
        uint32_t cursor_player = FIELD(uint16_t, &CURSOR.now.player, 0);
        uint32_t cursor_target = up | FIELD(uint8_t, &CURSOR.now.place, 0)
                                     | ((uint32_t)FIELD(uint8_t, &CURSOR.now.index, 0) << 8);
        CALL(Event_Post, event, cursor_player, cursor_target, 0);
        uint32_t a = CURSOR.now.player;
        uint32_t b = CURSOR.now.place;
        uint32_t c = CURSOR.now.index;
        r = CALL(Card_IdAt, a, b, c);
        CALL(Event_ShowFlip, 1 - effect->player, r);
        a = CURSOR.now.player;
        b = CURSOR.now.place;
        c = CURSOR.now.index;
        r = CALL(Card_IdAt, a, b, c);
        r = CALL(Card_Kind, r);
        CALL(Event_Post, EVENT_OF(1 - effect->player, EVENT_SHOW_HAND_CARD), r,
             (uint32_t)(uint16_t)c, 0);
        return 0;
    }
    if (step == 0x80) {
        CALL(Dialog_SetText, 0xf4);
        return 0x7f;
    }
    return 0;
}
