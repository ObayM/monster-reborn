#include "../decomp.h"

GAME_FN(0x5bc7d0, CDECLCALL, uint32_t, Ask_YesNo, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t buf[64];
    uint32_t old = GAME_VAR(uint32_t, Question_State);
    uint32_t sel = (old & 0xffff) >> 9;

    if (sel == 0) {
        uint8_t b = GAME_VAR(uint8_t, Duel_Seats);
        uint32_t bit = ((((uint32_t)b >> 1) & 3u) >> (param1 & 0x1fu)) & 1u;
        if (bit) {
            uint32_t id = param2 & 0xffff;
            if (id == 0x39 || id == 0x529 || id == 0x5f0)
                GAME_VAR(uint16_t, Question_Result) = 1;
            else
                GAME_VAR(uint16_t, Question_Result) = 0;
            return 1;
        }
        uint32_t nv = ((old & 0xfe00u) + 0x200u) ^ (old & 0x1ffu);
        FIELD(uint16_t, &GAME_VAR(uint32_t, Question_State), 0) = (uint16_t)nv;
        return 0;
    }

    if (sel != 1) {
        GAME_VAR(uint16_t, Question_Result) = GAME_VAR(uint16_t, Dialog_Answer);
        return 1;
    }

    uint32_t id = param2 & 0xffff;
    int flag = 1;

    if (id > 0x48a) {
        if (id == 0x529) {
            CALL(Text_Copy, (uint32_t)buf, 0xb);
        } else if (id == 0x5f0) {
            uint32_t r = CALL(Card_FromKind, param2);
            r = CALL(Card_Name, r);
            CALL(Format_ExpandString, (uint32_t)buf, 0xe, r);
        } else {
            uint32_t r = CALL(Card_FromKind, param2);
            r = CALL(Card_Name, r);
            CALL(Format_ExpandString, (uint32_t)buf, 0xfa, r);
        }
    } else if (id == 0x48a) {
        uint32_t r = CALL(Card_Name, param3);
        CALL(Format_ExpandString, (uint32_t)buf, 0x106, r);
        flag = 0;
    } else if (id == 0x39) {
        uint32_t r = CALL(Card_FromKind, param2);
        r = CALL(Card_Name, r);
        CALL(Format_ExpandString, (uint32_t)buf, 0xe3, r);
    } else if (id == 0x47d) {
        CALL(Text_Copy, (uint32_t)buf, 0xed);
        flag = 0;
    } else {
        uint32_t r = CALL(Card_FromKind, param2);
        r = CALL(Card_Name, r);
        CALL(Format_ExpandString, (uint32_t)buf, 0xfa, r);
    }

    CALL(Dialog_SetText, (uint32_t)buf);
    if (flag)
        CALL(Dialog_SetKind, 1, 0);

    uint32_t cur = GAME_VAR(uint32_t, Question_State);
    uint32_t nv = ((cur & 0xfe00u) + 0x200u) ^ (cur & 0x1ffu);
    FIELD(uint16_t, &GAME_VAR(uint32_t, Question_State), 0) = (uint16_t)nv;
    return 0;
}
