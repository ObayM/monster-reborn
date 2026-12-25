#include "../types/duel.h"

/* Last Will, Lady Panther, Crimson Sentry, Emperor Sem and The Forgiving Maiden */
/* adds to DUEL.list_step, given as bits 8 to 14 of the word */
static void add_list_step(uint32_t by)
{
    uint32_t word = GAME_VAR(uint16_t, ADDR(Duel_ListState));
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(word ^ ((((word & 0xff00) + by) ^ word) & 0x7f00));
}

/* Last Will, Lady Panther, Crimson Sentry, Emperor Sem and The Forgiving Maiden */
GAME_FN(0x5a4f00, CDECLCALL, uint32_t, EndPhase_AskSearchCards, (uint32_t player))
{
    char text[256] = {0};
    uint32_t count = EndPhase_SearchCardCount;
    uint32_t index = ((uint32_t)GAME_VAR(uint16_t, ADDR(Duel_ListState)) >> 8) & 0x7f;

    if ((int32_t)index >= (int32_t)count) {
        uint32_t rel = index - count;
        uint32_t kind = *(uint16_t *)(uintptr_t)(ADDR(EndPhase_SearchCards) + rel * 6);
        if (Dialog_Answer != 0) {
            uint32_t id = CALL(Card_FromKind, kind) & 0xffff;
            CALL(Effect_Queue, id | player << 31 | 0x085f0000, 0, 0);
        } else {
            CALL(Player_DropMark, player, kind, 0);
            add_list_step(0x100);
        }
        {
            uint32_t cards = EndPhase_SearchCardCount;
            uint32_t w = GAME_VAR(uint16_t, ADDR(Duel_ListState));
            uint32_t t = (((w & 0xff00) - (cards << 8)) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(w ^ t);
            uint32_t left_at = ((uint32_t)GAME_VAR(uint16_t, ADDR(Duel_ListState)) >> 8) & 0x7f;
            return (uint32_t)((int32_t)left_at >= (int32_t)cards);
        }
    }

    for (;;) {
        uint32_t kind = *(uint16_t *)(uintptr_t)(ADDR(EndPhase_SearchCards) + index * 6);
        uint32_t id = CALL(Card_FromKind, kind) & 0xffff;
        if (CALL(Effect_CanQueue, id | player << 31 | 0x085f0000, 0, 0) != 0) {
            if (IS_COMPUTER(player) || *(uint16_t *)(uintptr_t)(ADDR(EndPhase_SearchCardTable) + index * 6) == 0) {
                Dialog_Answer = 1;
            } else {
                CALL(Format_ExpandString, text, 0xfa, CALL(Card_Name, id));
                CALL(Dialog_SetText, text);
                CALL(Dialog_SetKind, 1, 0);
            }
            uint32_t w = GAME_VAR(uint16_t, ADDR(Duel_ListState));
            uint32_t cards = EndPhase_SearchCardCount;
            uint32_t t = (((cards << 8) + (w & 0xff00)) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(w ^ t);
            return 0;
        }
        add_list_step(0x100);
        count = EndPhase_SearchCardCount;
        index = ((uint32_t)GAME_VAR(uint16_t, ADDR(Duel_ListState)) >> 8) & 0x7f;
        if ((int32_t)index >= (int32_t)count)
            return 1;
    }
}
