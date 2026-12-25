#include "../decomp.h"

/* dispatches on the low byte of the mode word at Ask_TargetStep: 0/1 -> check, 2 -> bit update, else -> selector-based notify */
GAME_FN(0x5971a0, CDECLCALL, uint32_t, sub_5971a0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t state = (uint32_t)GAME_VAR(uint8_t, Ask_TargetStep);
    if (state <= 1) {
        if (CALL(Ask_593a20, (uint32_t)param_1, param_2) == 0)
            return 0;
    } else if (state == 2) {
        uint32_t r = CALL(Effect_GetTarget, (uint32_t)param_1, 0);
        uint32_t sel = CALL(Monster_Attribute, r & 0xff, (r >> 8) & 0xff);
        uint32_t sh = (((sel & 0xff) - 1u) & 31u);
        uint32_t mask = (1u << sh) ^ 0xffu;
        uint32_t bit = (uint32_t)(param_1[2] & 1);
        CALL(Question_Attribute, bit, 1, mask);
    } else {
        uint32_t v = (uint32_t)GAME_VAR(uint16_t, Question_Result);
        uint32_t idx = 1;
        if ((v & 1) == 0) {
            uint32_t ecx = 0;
            do {
                idx++;
                ecx++;
            } while ((v & (1u << (ecx & 31))) == 0);
        }
        CALL(sub_592a50, (uint32_t)param_1, idx);
        return 1;
    }
    {
        uint8_t al = GAME_VAR(uint8_t, Ask_TargetStep);
        uint8_t cl = (uint8_t)((uint8_t)(al + 1) ^ al);
        GAME_VAR(uint16_t, Ask_TargetStep) ^= (uint16_t)cl;
    }
    return 0;
}
