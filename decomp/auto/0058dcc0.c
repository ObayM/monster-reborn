#include "../decomp.h"

/* checks a global mode byte and a struct's flags, posts game events and bumps a counter; returns 0x7f on success */
GAME_FN(0x58dcc0, CDECLCALL, uint32_t, sub_58dcc0, (uint8_t *param)) {
    uint32_t mode = GAME_VAR(uint8_t, Ask_RunStep);
    uint32_t v, esi, edi, off, r;
    uint16_t w;
    uint8_t b1;

    if (mode == 0x7f) {
        r = CALL(Question_FinishFight, 0);
        return r & 0xffff0000u;
    }
    if (mode != 0x80)
        return (mode - 0x80u) & 0xffff0000u;

    if ((FIELD(uint8_t, param, 4) & 4) != 0)
        return 0;

    r = GAME_VAR(uint8_t, Duel_Flags);
    if ((r & 1) != 0 || (r & 2) == 0)
        return 0;

    if (CALL(Effect_TargetIsThere, param, 0, 0) == 0)
        return 0;

    v = CALL(Effect_GetTarget, param, 0);
    esi = v & 0xff;
    edi = (v >> 8) & 0xff;
    off = edi * 0x90u + (v & 1u) * 0xd44u;

    if ((FIELD(uint8_t, (uint8_t *)Place_Flags, off) & 2) == 0)
        return 0;
    if ((FIELD(uint32_t, (uint8_t *)Place_Card, off) & 0xfff) == 0)
        return 0;

    CALL(Event_Post,
               (uint32_t)((FIELD(uint8_t, param, 0x10) != 0 ? 0x8000u : 0u) | 0x35u),
               (uint32_t)FIELD(uint8_t, param, 0x11),
               1u, 0u);
    CALL(Duel_ChangeFlag, 1u, 0u);

    if ((FIELD(uint8_t, (uint8_t *)Place_Flags, off) & 1) != 0)
        CALL(Effect_SwitchPosition, param, esi, edi, 0u, 0u);

    w = FIELD(uint16_t, param, 0x12);
    b1 = (uint8_t)(w >> 8);
    if (b1 >= 5) {
        r = CALL(Event_Post,
                       (uint32_t)((esi != 0 ? 0x8000u : 0u) | 0x34u),
                       edi, 1u, 0u);
    } else {
        r = CALL(Event_Post,
                       (uint32_t)((esi != 0 ? 0x8000u : 0u) | 0x33u),
                       edi,
                       (uint32_t)b1,
                       (uint32_t)FIELD(uint8_t, param, 0x12) + 1u);
    }
    return (r & 0xffff0000u) | 0x7fu;
}
