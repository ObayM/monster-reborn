#include "../decomp.h"

GAME_FN(0x5a7a50, CDECLCALL, uint32_t, Standby_AskCurseOfFiend, (uint32_t param_1)) {
    uint32_t g;
    uint32_t nr;
    uint32_t ea;
    uint32_t idx;
    uint32_t val;
    uint32_t id;
    uint32_t r;
    uint32_t e;
    uint16_t w;
    uint8_t buf[256] = {0};

    g = GAME_VAR(uint32_t, Duel_ListState);
    nr = (g >> 8) & 0x7f;
    if (nr != 0) {
        if (GAME_VAR(uint16_t, Dialog_Answer) == 0)
            return 1;
        ea = param_1 & 1;
        idx = nr * 0x24 + ea * 0x351;
        id = ((uint32_t *)0xa55d74)[idx] & 0xfff;
        CALL(Event_Post, (param_1 != 0 ? 0x8000u : 0u) | 0x91u, nr, 0, 0);
        val = ((uint32_t *)0xa55d74)[idx];
        CALL(Effect_QueueAlways,
                   ((((nr & 0x1f) | (param_1 << 15)) << 16) | id),
                   ((val >> 12) & 1) + (((val >> 24) & 0x7f) << 1));
        g = GAME_VAR(uint32_t, Duel_ListState);
        GAME_VAR(uint32_t, Duel_ListState) = (g & 0xffff0000u) | (g & 0x80ffu);
        return 0;
    }
    g = GAME_VAR(uint32_t, Duel_ListState);
    GAME_VAR(uint32_t, Duel_ListState) = (g & 0xffff0000u) | (((g & 0x85ffu) | 0x500u) & 0xffffu);
    for (;;) {
        g = GAME_VAR(uint32_t, Duel_ListState);
        if ((g & 0x7f00u) >= 0xa00u)
            return 1;
        ea = param_1 & 1;
        nr = (g >> 8) & 0x7f;
        idx = nr * 0x24 + ea * 0x351;
        id = ((uint32_t *)0xa55d74)[idx] & 0xfff;
        r = CALL(Card_Kind, id);
        if ((uint16_t)r == 0x428) {
            r = CALL(Place_CanUseSet, param_1, nr, id);
            if (r != 0) {
                uint8_t b = GAME_VAR(uint8_t, Duel_Seats);
                e = (uint32_t)(b >> 1) & 3u;
                if ((e >> (param_1 & 31)) & 1u) {
                    GAME_VAR(uint16_t, Dialog_Answer) = 1;
                    return 0;
                }
                w = *(uint16_t *)((uint32_t *)Place_Card + idx);
                id = w & 0xfff;
                r = CALL(Card_Name, id);
                CALL(Format_ExpandString, buf, 0xfa, r);
                CALL(Dialog_SetText, buf);
                CALL(Dialog_SetKind, 1, 0);
                return 0;
            }
        }
        g = GAME_VAR(uint32_t, Duel_ListState);
        {
            uint32_t t = (((g & 0xff00u) + 0x100u) ^ g) & 0x7f00u;
            GAME_VAR(uint32_t, Duel_ListState) = (g & 0xffff0000u) | ((g ^ t) & 0xffffu);
        }
    }
}
