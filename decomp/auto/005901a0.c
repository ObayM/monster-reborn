#include "../types/duel.h"

/* Lady Panther, Crimson Sentry, Emperor Sem and The Forgiving Maiden: return a card from the
 * graveyard to the deck or hand, and leave the mark that counts the effect as answered */
GAME_FN(0x5901a0, CDECLCALL, uint16_t, Run_TakeBackFromGrave, (Effect *effect)) {
    uint16_t from = effect->from;
    if ((from & 0x3000) != 0x2000) {
        uint32_t card_id = effect->id;
        uint32_t player = (((uint32_t)from >> 14) & 1) ^ (from & 1);
        CALL(Player_AddMark, player, card_id, 3);
        uint32_t computer = ((uint32_t)Duel_Seats >> 1) & 3;
        uint16_t seat = (uint16_t)computer;
        seat = (uint16_t)((uint32_t)seat >> (player & 31));
        if (((uint8_t)~seat & 1) != 0) {
            CALL(Dialog_SetText, 0x9c);
        }
        return 0;
    }

    uint8_t step = Ask_RunStep;
    if (step == 0x7e) {
        uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
        uint32_t diff = kind - KIND_LADY_PANTHER;
        if (diff > 0xe) return 0;
        switch (kind) {
        case KIND_LADY_PANTHER: {
            uint32_t word1 = ((Card *)CALL(Table_GetEntry))->word;
            uint32_t word2 = ((Card *)CALL(Table_GetEntry))->word;
            uint32_t serial = ((word2 >> 12) & 1) + ((word1 >> 24) & 0x7f) * 2;
            uint32_t player = effect->from & 1;
            CALL(Grave_ToDeck, player, serial, 1);
            return 0;
        }
        case KIND_CRIMSON_SENTRY:
        case KIND_EMPEROR_SEM: {
            uint32_t word1 = ((Card *)CALL(Table_GetEntry))->word;
            uint32_t word2 = ((Card *)CALL(Table_GetEntry))->word;
            uint32_t serial = ((word2 >> 12) & 1) + ((word1 >> 24) & 0x7f) * 2;
            uint32_t player = effect->from & 1;
            CALL(Grave_ToDeck, player, serial, 0);
            return 0;
        }
        case KIND_THE_FORGIVING_MAIDEN: {
            uint32_t card = CALL(Table_GetEntry);
            uint32_t player = effect->from & 1;
            CALL(Grave_ToHandBy, effect, player, card);
            return 0;
        }
        default:
            return 0;
        }
    }
    if (step == 0x7f) {
        uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
        uint32_t player = effect->from & 1;
        CALL(Selection_Open, player, 6, kind, 0);
        return 0x7e;
    }
    if (step == 0x80) {
        uint32_t kind = CALL(Card_Kind, effect->id);
        uint32_t player = effect->from & 1;
        uint32_t built = CALL(Selection_Build, player, kind, 0);
        if (built == 0) return 0;
        uint16_t from = effect->from;   /* read again, the selection may have changed it */
        uint32_t computer = ((uint32_t)Duel_Seats >> 1) & 3;
        uint16_t seat = (uint16_t)computer;
        seat = (uint16_t)((uint32_t)seat >> (from & 1));
        if ((seat & 1) != 0) {
            uint32_t picker = from & 1;
            CALL(Cpu_PickCard, picker, effect->id, 0);
            return 0x7e;
        }
        uint32_t picked_kind = CALL(Card_Kind, effect->id) & 0xffff;
        uint32_t diff = picked_kind - KIND_LADY_PANTHER;
        if (diff > 0xe) return 0x7f;
        switch (picked_kind) {
        case KIND_LADY_PANTHER:
        case KIND_CRIMSON_SENTRY:
            CALL(Dialog_SetText, 0x4c);
            return 0x7f;
        case KIND_EMPEROR_SEM:
            CALL(Dialog_SetText, 0x4e);
            return 0x7f;
        case KIND_THE_FORGIVING_MAIDEN:
            CALL(Dialog_SetText, 0x4d);
            return 0x7f;
        default:
            return 0x7f;
        }
    }
    return 0;
}
