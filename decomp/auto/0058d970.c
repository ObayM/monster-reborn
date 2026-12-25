#include "../decomp.h"

/* Checks a state byte and posts an event for a matching input record. */
GAME_FN(0x58D970, CDECLCALL, uint32_t, sub_58d970, (uint8_t *base)) {
    uint32_t g = GAME_VAR(uint8_t, Ask_RunStep);

    if (g == 0x7Fu) {
        uint32_t r = CALL(Question_FinishFight, 1);
        return r & 0xFFFF0000u;
    }

    if (g == 0x80u) {
        if ((base[0x04] & 0x04u) != 0) {
            return 0;
        }
        if (CALL(Effect_TargetIsThere, base, 0, 0) == 0) {
            return 0;
        }

        uint32_t v = CALL(Effect_GetTarget, base, 0);
        uint32_t p1 = (base[0x02] & 1u) ? 0x0033u : 0x8033u;
        uint32_t p2 = (uint32_t)base[0x11];
        uint32_t p3 = (v & 0xFFFF0000u) | ((v >> 8) & 0xFFu);
        uint32_t p4 = (uint32_t)(uint8_t)v + 1u;
        uint32_t r = CALL(Event_Post, p1, p2, p3, p4);
        return (r & 0xFFFF0000u) | 0x7Fu;
    }

    return (g - 0x80u) & 0xFFFF0000u;
}
