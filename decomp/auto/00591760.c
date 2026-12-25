#include "../types/events.h"

GAME_FN(0x591760, CDECLCALL, uint16_t, Run_BurialFromDifferentDimension, (Effect *effect, Effect *cause)) {
    if (effect->negated) {
        return 0;
    }

    switch (Ask_RunStep) {
    case 0x7d: {
        for (int i = 1; i <= 3; i++) {
            uint32_t entry = CALL(Selection_GetEntryByNumber, i);
            Card *card = (Card *)entry;
            uint32_t word = card->word;
            uint32_t player = effect->player;
            uint32_t source = (Card_Serial(word) << 8) | (PLACE_BANISHED << 1) | player;
            uint32_t destination = (entry & 0xffff0000u) | player | 0x11c;
            CALL(Event_Post, EVENT_MOVE_CARD, source, destination, 0);
        }
        return 0;
    }
    case 0x7e: {
        uint32_t kind = CALL(Card_Kind, effect->id) & 0xffffu;
        CALL(Selection_Open, effect->player, 9, kind, 0);
        return 0x7d;
    }
    case 0x80: {
        if (CALL(CanUse_BurialFromDifferentDimension, effect, cause, 0) == 0) {
            return 0;
        }
        uint16_t step_word = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        uint8_t step = Ask_RunStep;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = step_word ^ (uint16_t)(uint8_t)((step - 1) ^ step);
    }
    /* fall through */
    case 0x7f: {
        if (CALL(Selection_Build, effect->player, KIND_BURIAL_FROM_A_DIFFERENT_DIMENSION, 0) != 0) {
            CALL(Dialog_SetText, 0x5a);
            return 0x7e;
        }
        break;
    }
    }
    return 0;
}
