#include "../decomp.h"

GAME_FN(0x5bcc70, CDECLCALL, uint32_t, Question_Ask, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint32_t cur = GAME_VAR(uint32_t, Question_State);
    uint32_t v = ((((p2 & 0x3f) << 1) | (p1 & 1)) << 2) | (cur & 0xfe03);
    GAME_VAR(uint16_t, Question_Arg2) = (uint16_t)p4;
    GAME_VAR(uint16_t, Question_State) = (uint16_t)v;
    GAME_VAR(uint16_t, Question_Arg) = (uint16_t)p3;
    return CALL(Question_Start);
}
