#include "../decomp.h"

typedef struct Cmd583d20 {
    uint16_t w0;     /* 0x00 */
    uint16_t w1;     /* 0x02 */
    uint8_t  flags;  /* 0x04 */
} Cmd583d20;
_Static_assert(offsetof(Cmd583d20, w0) == 0 && offsetof(Cmd583d20, w1) == 2 && offsetof(Cmd583d20, flags) == 4, "Cmd583d20");

/* dispatch a script/AI command byte and return the next command byte */
GAME_FN(0x583d20, CDECLCALL, uint16_t, ScriptCmd_Exec, (Cmd583d20 *cmd)) {
    uint32_t op, b, w1b, m;

    if ((cmd->flags & 4) != 0)
        return 0;

    op = GAME_VAR(uint8_t, Ask_RunStep);
    if ((uint32_t)(op - 0x64) > 0x1c)
        return 0;

    b = (uint32_t)(cmd->w1 & 1);
    w1b = b;

    switch (op) {
    case 100: {
        uint32_t v = ((w1b << 15) | 0x60);
        CALL(Event_Post, v, 0, 0, 0);
        return 1;
    }
    case 0x78:
        CALL(Question_ViewOpponentsDeck, 1 - b);
        return 100;
    case 0x7e: {
        uint32_t p = CALL(Table_GetEntry);
        uint32_t v = *(uint16_t *)(uintptr_t)p;
        uint32_t u = CALL(Card_Kind, v & 0xfff);
        if (CALL(CardBank_FindAndPost, cmd->w1 & 1u, u) != 0) {
            uint32_t msk;
            uint8_t idx;
            p = CALL(Table_GetEntry);
            v = *(uint16_t *)(uintptr_t)p;
            msk = v & 0xfff;
            CALL(Event_ShowFlip, cmd->w1 & 1u, msk);
            idx = ((uint8_t *)&GAME_VAR(uint8_t, Player_HandCount))[(cmd->w1 & 1u) * 0xd44];
            p = CALL(Table_GetEntry);
            v = *(uint16_t *)(uintptr_t)p;
            u = CALL(Card_Kind, v & 0xfff);
            CALL(Event_Post, (((cmd->w1 & 1u) << 15) | 0x1f), u, (uint32_t)idx, 0);
        }
        return 100;
    }
    case 0x7f: {
        uint32_t r = CALL(Card_Kind, (uint32_t)cmd->w0);
        CALL(Selection_Open, b, 6, r & 0xffff, 0);
        return 0x7e;
    }
    case 0x80: {
        uint32_t r = CALL(Card_Kind, (uint32_t)cmd->w0);
        if (CALL(Selection_Build, b, r, 0) == 0) {
            m = (GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3;
            if ((~((uint8_t)(m >> (cmd->w1 & 1u))) & 1) != 0)
                CALL(Dialog_SetText, 0x15);
            return 0x78;
        }
        m = (GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3;
        if (((m >> (int8_t)(cmd->w1 & 1)) & 1) != 0) {
            CALL(Cpu_PickCard, cmd->w1 & 1u, (uint32_t)cmd->w0, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, 0x16);
        return 0x7f;
    }
    default:
        return 0;
    }
}
