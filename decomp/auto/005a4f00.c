#include "../decomp.h"

/* Last Will, Lady Panther, Crimson Sentry, Emperor Sem and The Forgiving Maiden */
GAME_FN(0x5a4f00, CDECLCALL, uint32_t, EndPhase_AskSearchCards, (uint32_t param_1))
{
    uint8_t buf[256] = {0};
    uint32_t dat = GAME_VAR(uint32_t, EndPhase_SearchCardCount);
    uint32_t idx = ((uint32_t)GAME_VAR(uint16_t, Duel_ListState) >> 8) & 0x7f;

    if ((int32_t)idx >= (int32_t)dat) {
        uint32_t rel = idx - dat;
        uint32_t elem = *(uint16_t *)(uintptr_t)(EndPhase_SearchCards + rel * 6u);
        if (GAME_VAR(uint16_t, Dialog_Answer) != 0) {
            uint32_t id = CALL(Card_FromKind, elem) & 0xffff;
            uint32_t v = id | (param_1 << 31) | 0x085f0000;
            CALL(Effect_Queue, v, 0, 0);
        } else {
            CALL(Player_DropMark, param_1, elem, 0);
            uint32_t w = GAME_VAR(uint16_t, Duel_ListState);
            uint32_t t = (((w & 0xff00) + 0x100) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, Duel_ListState) = (uint16_t)(w ^ t);
        }
        {
            uint32_t dat2 = GAME_VAR(uint32_t, EndPhase_SearchCardCount);
            uint32_t w = GAME_VAR(uint16_t, Duel_ListState);
            uint32_t t = (((w & 0xff00) - (dat2 << 8)) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, Duel_ListState) = (uint16_t)(w ^ t);
            uint32_t newidx = ((uint32_t)GAME_VAR(uint16_t, Duel_ListState) >> 8) & 0x7f;
            return (uint32_t)((int32_t)newidx >= (int32_t)dat2);
        }
    }

    for (;;) {
        uint32_t elem = *(uint16_t *)(uintptr_t)(EndPhase_SearchCards + idx * 6u);
        uint32_t id = CALL(Card_FromKind, elem) & 0xffff;
        uint32_t v = id | (param_1 << 31) | 0x085f0000;
        uint32_t r = CALL(Effect_CanQueue, v, 0, 0);
        if (r != 0) {
            uint8_t b = GAME_VAR(uint8_t, Duel_Seats);
            uint32_t s = ((((uint32_t)b >> 1) & 3u) >> (param_1 & 0x1fu)) & 1u;
            if (s != 0 || *(uint16_t *)(uintptr_t)(0x5efa48u + idx * 6u) == 0) {
                GAME_VAR(uint16_t, Dialog_Answer) = 1;
            } else {
                uint32_t a = CALL(Card_Name, id);
                CALL(Format_ExpandString, (uint32_t)(uintptr_t)buf, 0xfa, a);
                CALL(Dialog_SetText, (uint32_t)(uintptr_t)buf);
                CALL(Dialog_SetKind, 1, 0);
            }
            uint32_t w = GAME_VAR(uint16_t, Duel_ListState);
            uint32_t dat2 = GAME_VAR(uint32_t, EndPhase_SearchCardCount);
            uint32_t t = (((dat2 << 8) + (w & 0xff00)) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, Duel_ListState) = (uint16_t)(w ^ t);
            return 0;
        }
        {
            uint32_t w = GAME_VAR(uint16_t, Duel_ListState);
            uint32_t t = (((w & 0xff00) + 0x100) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, Duel_ListState) = (uint16_t)(w ^ t);
        }
        dat = GAME_VAR(uint32_t, EndPhase_SearchCardCount);
        idx = ((uint32_t)GAME_VAR(uint16_t, Duel_ListState) >> 8) & 0x7f;
        if ((int32_t)idx >= (int32_t)dat)
            return 1;
    }
}
