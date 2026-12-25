#include "../decomp.h"

GAME_FN(0x589a90, CDECLCALL, uint32_t, Run_Confiscation, (uint8_t *param)) {
    if ((param[4] & 4) == 0) {
        uint32_t b = *(uint8_t *)ADDR(Ask_RunStep);
        if (b == 0x7f) {
            uint32_t d = param[2] & 1;
            uint32_t w = *(uint16_t *)ADDR(Question_Result);
            uint32_t r = CALL(Hand_Discard, 1 - d, w, 1);
            return r & 0xffff0000u;
        }
        if (b == 0x80) {
            uint32_t d = param[2] & 1;
            uint32_t c = param[6] & 1;
            if (c == d) {
                uint32_t r = CALL(Question_Discard, c, 1, 0, 0);
                return r & 0xffff0000u;
            } else {
                uint32_t r = CALL(Question_OpponentsHandCard, d);
                return (r & 0xffff0000u) | 0x7f;
            }
        }
    }
    return ((uint32_t)param) & 0xffff0000u;
}
