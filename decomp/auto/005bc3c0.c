#include "../decomp.h"

GAME_FN(0x5bc3c0, CDECLCALL, uint32_t, Duel_Finish, (void)) {
    uint16_t wfa = GAME_VAR(uint16_t, Duel_Phase);
    uint16_t mask = wfa & 0x10;
    if (mask != 0 && (GAME_VAR(uint8_t, Pending_Questions) & 0x20) != 0)
        return 1;

    uint32_t st = (uint32_t)GAME_VAR(uint16_t, Duel_TurnStep) >> 8;
    if (st == 0) {
        if (((GAME_VAR(uint32_t, Player_BanishedCount) & 0x200) != 0) ||
            ((GAME_VAR(uint32_t, 0xa56ab0) & 0x200) != 0)) {
            uint32_t ecx = GAME_VAR(uint32_t, Duel_Seats);
            uint32_t idx = ecx & 1;
            uint32_t e;
            if ((*(uint16_t *)(Player_BanishedCount + idx * 0x351 * 4) & 0x200) != 0)
                e = idx;
            else
                e = (~ecx) & 1;
            CALL(Event_Post, e ? 0x8005u : 0x0005u, 0, 0, 0);
        }
        if (((GAME_VAR(uint32_t, Player_BanishedCount) & 0x400) != 0) ||
            ((GAME_VAR(uint32_t, 0xa56ab0) & 0x400) != 0)) {
            uint32_t ecx = GAME_VAR(uint32_t, Duel_Seats);
            uint32_t idx = ecx & 1;
            uint32_t e;
            if ((*(uint16_t *)(Player_BanishedCount + idx * 0x351 * 4) & 0x400) != 0)
                e = idx;
            else
                e = (~ecx) & 1;
            CALL(Event_Post, e ? 0x8006u : 0x0006u, 0, 0, 0);
        }
        {
            uint32_t s = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) >> 6) & 3;
            CALL(Match_AddResult, s);
        }
        {
            uint32_t s = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) >> 6) & 3;
            if (s == 1) {
                uint32_t v = (GAME_VAR(uint32_t, Duel_Seats) << 15) | 4;
                CALL(Event_Post, v, 0, 0, 0);
            } else if (s == 2) {
                uint32_t v = (GAME_VAR(uint32_t, Duel_Seats) << 15) | 4;
                CALL(Event_Post, v, 1, 0, 0);
            } else if (s == 3) {
                uint32_t v = (GAME_VAR(uint32_t, Duel_Seats) << 15) | 4;
                CALL(Event_Post, v, 2, 0, 0);
            }
        }
    } else if (st == 1) {
        if (GAME_VAR(uint16_t, Event_Count) != 0)
            return 0;
        if (mask == 0)
            return 1;
        {
            uint32_t s = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) >> 6) & 3;
            CALL(Net_SendWords, 0xf002, s, 0, 0);
        }
    } else {
        return 0;
    }

    {
        uint16_t w = GAME_VAR(uint16_t, Duel_TurnStep);
        uint32_t ecx = (uint32_t)(w & 0xff00u) + 0x100;
        ecx ^= (uint32_t)(w & 0xffu);
        GAME_VAR(uint16_t, Duel_TurnStep) = (uint16_t)ecx;
    }
    return 0;
}
