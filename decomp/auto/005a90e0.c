#include "../decomp.h"

GAME_FN(0x5a90e0, CDECLCALL, uint32_t, Ask_Discard, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint32_t edx;
    uint32_t st;
    uint32_t v;

    if (GAME_VAR(uint8_t, Player_HandCount + (p1 & 1) * 3396) == 0) {
        return 1;
    }
    edx = GAME_VAR(uint32_t, Question_State);
    st = (edx & 0xffff) >> 9;
    if (st == 0) {
        v = GAME_VAR(uint32_t, Discard_Left);
        v ^= (v ^ p2) & 0xff;
        GAME_VAR(uint32_t, Discard_Left) = v;
    } else {
        uint32_t t;
        if (st != 1) {
            return 1;
        }
        t = (GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
        if (((t >> (p1 & 31)) & 1) == 0) {
            CALL(Cursor_Set, p1, 0xb, 0);
            CALL(Dialog_SetText, 0xeb);
            CALL(Dialog_SetKind, 8, 0);
            edx = GAME_VAR(uint32_t, Question_State);
        } else if (GAME_VAR(uint8_t, Discard_Left) != 0) {
            uint32_t r = CALL(Cpu_PickDiscardOf, p1, p3, 0, 0);
            CALL(Hand_Discard, p1, r, p4);
            v = GAME_VAR(uint32_t, Discard_Left);
            v ^= ((v - 1) ^ v) & 0xff;
            GAME_VAR(uint32_t, Discard_Left) = v;
            return 0;
        }
    }
    GAME_VAR(uint16_t, Question_State) = (uint16_t)(((edx & 0xfe00) + 0x200) ^ (edx & 0x1ff));
    return 0;
}
