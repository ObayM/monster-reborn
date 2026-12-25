#include "../decomp.h"

/* Validates a record and, when eligible, posts event 0x33 and returns 0x7f */
GAME_FN(0x58dbd0, CDECLCALL, uint16_t, sub_58dbd0, (uint8_t *param)) {
    uint32_t mode = GAME_VAR(uint8_t, Ask_RunStep);

    if (mode == 0x7f) {
        CALL(Question_FinishFight, 1);
        return 0;
    }
    if (mode != 0x80)
        return 0;

    if ((FIELD(uint8_t, param, 0x04) & 0x04) != 0)
        return 0;

    uint32_t w2 = FIELD(uint16_t, param, 0x02);
    uint32_t entry = (&GAME_VAR(uint32_t, Place_Card))[
        ((w2 >> 1) & 0x1f) * 36u + (w2 & 1u) * 849u
    ];
    if ((uint16_t)(entry & 0x0fffu) != FIELD(uint16_t, param, 0x00))
        return 0;

    uint32_t flags = GAME_VAR(uint8_t, Duel_Flags);
    if ((flags & 1u) != 0 || (flags & 2u) == 0)
        return 0;

    if (CALL(Effect_TargetIsThere, param, 0, 0) == 0)
        return 0;

    uint32_t v2 = CALL(Effect_GetTarget, param, 0);
    uint64_t v3 = CALL64(Target_JamDefender, param, v2);
    if ((uint32_t)v3 == 0)
        return 0;

    uint32_t eax_ret = (uint32_t)v3;
    uint32_t edx_ret = (uint32_t)(v3 >> 32);

    uint32_t arg4 = (eax_ret & 0xffff0000u) | ((v2 & 0xffu) + 1u);
    uint32_t arg3 = (edx_ret & 0xffff0000u) | ((v2 >> 8) & 0xffu);
    uint32_t arg2 = FIELD(uint8_t, param, 0x11);
    uint32_t arg1 = (FIELD(uint8_t, param, 0x10) != 0 ? 0x8000u : 0u) | 0x33u;

    CALL(Event_Post, arg1, arg2, arg3, arg4);
    return 0x7f;
}
