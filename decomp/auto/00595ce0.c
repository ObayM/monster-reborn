#include "../decomp.h"

/* Handles a mode-dependent event post and advances the mode byte; returns 1 for an unknown mode. */
GAME_FN(0x595ce0, CDECLCALL, uint32_t, sub_595ce0, (uint8_t *p))
{
    uint8_t mode = GAME_VAR(uint8_t, Ask_TargetStep);

    if (mode == 0) {
        FIELD(uint16_t, p, 4) &= 0x1fff;
        uint32_t a2 = (uint32_t)FIELD(uint16_t, p, 0);
        uint32_t a1 = (uint32_t)FIELD(uint8_t, p, 2) & 1u;
        CALL(Question_MonsterType, a1, a2);
    } else if (mode == 1) {
        uint32_t globalword = (uint32_t)GAME_VAR(uint16_t, Question_Result);
        uint32_t a3 = (uint16_t)(globalword + 1u);

        uint32_t w = (uint32_t)FIELD(uint16_t, p, 2);
        uint32_t packed = ((uint32_t)(uintptr_t)p & 0xffff0000u) | w;
        uint32_t a1 = (packed << 15) | 0x88u;
        uint32_t a2 = ((w & 0xffu) >> 1) & 0x1fu;

        CALL(Event_Post, a1, a2, a3, 0u);
    } else {
        return 1;
    }

    uint8_t cur = GAME_VAR(uint8_t, Ask_TargetStep);
    uint16_t delta = (uint16_t)(((uint32_t)(uint8_t)(cur + 1u) ^ (uint32_t)cur) & 0xffu);
    GAME_VAR(uint16_t, Ask_TargetStep) ^= delta;
    return 0;
}
