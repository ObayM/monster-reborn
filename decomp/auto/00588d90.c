#include "../decomp.h"

/* Card-match check: matches two card descriptors by id/flag and posts an event / sets flags on success; always returns 0 in the 16-bit result */
GAME_FN(0x588d90, CDECLCALL, uint32_t, sub_588d90, (uint16_t *param_1, uint16_t *param_2))
{
    uint32_t r;
    uint32_t id;
    uint32_t mask;
    uint32_t sub;
    uint32_t w;
    uint32_t bit;
    uint32_t slot;
    uint32_t tv;
    uint32_t eax;

    if ((param_1[2] & 4) != 0) return 0;
    if (param_2 == 0) return 0;
    if (GAME_VAR(uint8_t, 0xa55c8a) != 0x80) return 0;

    r = CALL_CDECL(0x4022e0, (uint32_t)param_1[0]);
    id = r & 0xffffu;

    if (id > 0x426u) {
        if (id == 0x5f5u || id == 0x5fbu) {
            goto case_405;
        }
        if (id != 0x5fau) {
            return (id - 0x5fbu) & 0xffff0000u;
        }
        /* id == 0x5fa */
        w = param_1[1];
        bit = w & 1u;
        slot = (w >> 1) & 0x1fu;
        tv = *(const uint32_t *)(uintptr_t)(0xa55d74u + slot * 0x90u + bit * 0xd44u);
        if ((tv & 0xfffu) != (uint32_t)param_1[0]) return 0;
        r = CALL_CDECL(0x567620, (uint32_t)param_2[0], 0xffffffffu);
        if (r == 0) return 0;
        *(uint8_t *)((uint8_t *)param_2 + 4) |= 0x0eu;
        return r & 0xffff0000u;
    }

    if (id == 0x426u) {
        r = CALL_CDECL(0x4022e0, (uint32_t)param_2[0]);
        if ((r & 0xffffu) != 0x29fu) return r & 0xffff0000u;
        if (((param_2[1] ^ param_1[1]) & 1u) == 0) return r & 0xffff0000u;
        param_2[2] |= 4;
        mask = 0x7e0u << ((0x10u - (((uint32_t)param_1[1] & 1u) << 4)) & 31u);
        r = CALL_CDECL(0x576940, (uint32_t)(uintptr_t)param_1, mask);
        return r & 0xffff0000u;
    }

    eax = id - 0x3fbu;
    if (eax > 0xbu) return eax & 0xffff0000u;

    if (id == 0x3fbu) {
        sub = CALL_CDECL(0x4022e0, (uint32_t)param_2[0]);
        if ((sub & 0xffffu) != 0x14fu) return sub & 0xffff0000u;
        if (((param_2[1] ^ param_1[1]) & 1u) == 0) return sub & 0xffff0000u;
        param_2[2] |= 4;
        mask = 0x1fu << ((0x10u - (((uint32_t)param_1[1] & 1u) << 4)) & 31u);
        r = CALL_CDECL(0x576940, (uint32_t)(uintptr_t)param_1, mask);
        return r & 0xffff0000u;
    }
    if (id == 0x3fdu) {
        sub = CALL_CDECL(0x4022e0, (uint32_t)param_2[0]);
        if ((sub & 0xffffu) != 0x3f0u) return sub & 0xffff0000u;
        w = param_2[1];
        if (((w ^ param_1[1]) & 1u) == 0) return sub & 0xffff0000u;
        param_2[2] |= 4;
        eax = (sub & 0xffff0000u) | w;
        eax = (eax << 15) | 0xb1u;
        r = CALL_CDECL(0x5b9170, eax, (w >> 1) & 0x1fu, 1u, 0u);
        return r & 0xffff0000u;
    }
    if (id == 0x3feu) {
        sub = CALL_CDECL(0x4022e0, (uint32_t)param_2[0]);
        if ((sub & 0xffffu) != 0x150u) return sub & 0xffff0000u;
        if (((param_2[1] ^ param_1[1]) & 1u) == 0) return sub & 0xffff0000u;
        param_2[2] |= 4;
        w = param_1[1];
        bit = w & 1u;
        mask = (1u << ((((w >> 1) & 0x1fu) + (bit << 4)) & 31u))
             | (0x1fu << ((0x10u - (bit << 4)) & 31u));
        r = CALL_CDECL(0x576940, (uint32_t)(uintptr_t)param_1, mask);
        return r & 0xffff0000u;
    }
    if (id == 0x405u || id == 0x406u) {
        goto case_405;
    }
    return 0;

case_405:
    w = param_2[1];
    CALL_CDECL(0x5b9170, (w << 15) | 0xb1u, (w >> 1) & 0x1fu, 1u, 0u);
    *(uint8_t *)((uint8_t *)param_2 + 4) |= 0x0eu;
    r = CALL_CDECL(0x5778b0, (uint32_t)(uintptr_t)param_1, w & 1u, (w >> 1) & 0x1fu);
    return r & 0xffff0000u;
}
