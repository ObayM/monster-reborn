#include "../types/cursor.h"
#include "../types/events.h"

/* One step of the command that searches the deck for a card; returns the step to run next */
typedef struct Cmd Cmd;
struct Cmd {
    uint16_t card;          /* 0x00  the card to look for */
    union {
        uint16_t w1;        /* 0x02  bit 0: whose deck to search, the rest is not used */
        struct {
            uint8_t player; /*       the same bit, read as a byte by most steps */
            uint8_t other;
        };
    };
    uint8_t flags;          /* 0x04  bit 2: the search is over */
};
_Static_assert(offsetof(Cmd, card) == 0 && offsetof(Cmd, w1) == 2 && offsetof(Cmd, flags) == 4, "Cmd");

GAME_FN(0x58add0, CDECLCALL, uint16_t, Run_SearchDeck, (Cmd *cmd)) {
    if (cmd->flags & 4) return 0;

    uint32_t step = (uint32_t)Ask_RunStep - 0x7cu;
    if (step > 4) return 0;

    switch (step) {
    case 0: {   /* 0x7c: the card is out of the deck, shuffle it and be done */
        uint32_t number = (((uint32_t)cmd->w1 & 1u) << 15) | EVENT_SHUFFLE_DECK;
        CALL(Event_Post, number, 1u, 0u, 0u);
        return 1;
    }
    case 1: {   /* 0x7d: look for the card in the deck, show it when it turns up */
        uint16_t *entry = (uint16_t *)CALL(Table_GetEntry);
        uint32_t kind = CALL(Card_Kind, *entry & 0xfffu);
        if (CALL(CardBank_FindAndPost, cmd->player & 1u, kind)) {
            entry = (uint16_t *)CALL(Table_GetEntry);
            CALL(Event_ShowFlip, cmd->player & 1u, *entry & 0xfffu);
            uint32_t hand_count = PLAYER_OF(cmd->player)->hand_count;
            entry = (uint16_t *)CALL(Table_GetEntry);
            kind = CALL(Card_Kind, *entry & 0xfffu);
            CALL(Event_Post, (((uint32_t)cmd->w1 & 1u) << 15) | EVENT_SHOW_HAND_CARD, kind, hand_count, 0u);
        }
        return 0x7c;
    }
    case 2: {   /* 0x7e: open the list of cards to pick from */
        uint32_t kind = (uint16_t)CALL(Card_Kind, cmd->card);
        CALL(Selection_Open, cmd->player & 1u, 6u, kind, 0u);
        return 0x7d;
    }
    case 3: {   /* 0x7f: the answer to the question whether to search again */
        if (Dialog_Answer != 0) {
            CALL(Dialog_SetText, 0x33u);
            return 0x7e;
        }
        return 0;
    }
    case 4: {   /* 0x80: offer every matching card of the deck */
        uint32_t kind = CALL(Card_Kind, cmd->card);
        if (CALL(Selection_Build, cmd->player & 1u, kind, 0u)) {
            uint32_t player = cmd->w1 & 1u;
            uint32_t computer_bits = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3u;
            if (((computer_bits >> (player & 31u)) & 1u) != 0) {
                CALL(Cpu_PickCard, cmd->player & 1u, cmd->card, 0u);
                return 0x7d;
            }
            uint32_t kind2 = (uint16_t)CALL(Card_Kind, cmd->card);
            uint32_t text;
            if (kind2 == KIND_SENJU_OF_THE_THOUSAND_HANDS) text = 0x31u;
            else if (kind2 == KIND_SONIC_BIRD) text = 0x32u;
            else return 0;
            CALL(Dialog_SetText, text);
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0u);
            return 0x7f;
        } else {
            uint32_t player = cmd->w1 & 1u;
            uint32_t computer_bits = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3u;
            if (((computer_bits >> (player & 31u)) & 1u) == 0) {
                CALL(Dialog_SetText, 0x15u);
                return 1;
            }
            return 0;
        }
    }
    }
    return 0;
}
