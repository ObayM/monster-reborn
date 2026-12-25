#include "../decomp.h"

/* the arguments of the command that asks which monster to take from the Deck */
typedef struct Cmd583d20 {
    uint16_t card;    /* 0x00  the monster to look for */
    uint16_t player;  /* 0x02  bit 0: whose turn it is to pick */
    uint8_t  flags;   /* 0x04 */
} Cmd583d20;
_Static_assert(offsetof(Cmd583d20, card) == 0 && offsetof(Cmd583d20, player) == 2 && offsetof(Cmd583d20, flags) == 4, "Cmd583d20");

/* carries the "add a monster from the Deck" question one step further */
GAME_FN(0x583d20, CDECLCALL, uint16_t, Run_SearchMonster, (Cmd583d20 *cmd)) {
    uint32_t step, player, seats;

    if ((cmd->flags & 4) != 0)
        return 0;

    step = Ask_RunStep;
    if ((uint32_t)(step - 0x64) > 0x1c)
        return 0;

    player = (uint32_t)(cmd->player & 1);

    switch (step) {
    case 0x64:
        CALL(Event_Post, (player << 15) | 0x60, 0, 0, 0);
        return 1;
    case 0x78:
        CALL(Question_ViewOpponentsDeck, 1 - player);
        return 0x64;
    case 0x7e: {
        uint32_t entry, word, kind, id;
        uint8_t hand_count;
        entry = CALL(Table_GetEntry);
        word = *(uint16_t *)(uintptr_t)entry;
        kind = CALL(Card_Kind, word & 0xfff);
        if (CALL(CardBank_FindAndPost, cmd->player & 1u, kind) != 0) {
            entry = CALL(Table_GetEntry);
            word = *(uint16_t *)(uintptr_t)entry;
            id = word & 0xfff;
            CALL(Event_ShowFlip, cmd->player & 1u, id);
            hand_count = ((uint8_t *)&Player_HandCount)[(cmd->player & 1u) * 0xd44];
            entry = CALL(Table_GetEntry);
            word = *(uint16_t *)(uintptr_t)entry;
            kind = CALL(Card_Kind, word & 0xfff);
            CALL(Event_Post, ((cmd->player & 1u) << 15) | 0x1f, kind, (uint32_t)hand_count, 0);
        }
        return 0x64;
    }
    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, (uint32_t)cmd->card);
        CALL(Selection_Open, player, 6, kind & 0xffff, 0);
        return 0x7e;
    }
    case 0x80: {
        uint32_t kind = CALL(Card_Kind, (uint32_t)cmd->card);
        if (CALL(Selection_Build, player, kind, 0) == 0) {
            seats = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3;
            if ((~((uint8_t)(seats >> (cmd->player & 1u))) & 1) != 0)
                CALL(Dialog_SetText, STR(0x15, "There are no cards to be added from your Deck."));
            return 0x78;
        }
        seats = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3;
        if (((seats >> (int8_t)(cmd->player & 1)) & 1) != 0) {
            CALL(Cpu_PickCard, cmd->player & 1u, (uint32_t)cmd->card, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, STR(0x16, "Please select a monster in the list to be added to your hand from your Deck."));
        return 0x7f;
    }
    default:
        return 0;
    }
}
