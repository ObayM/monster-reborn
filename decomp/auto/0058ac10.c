#include "../decomp.h"

/* dispatch a phase-specific action and return its result code */
GAME_FN(0x58ac10, CDECLCALL, uint16_t, sub_58ac10, (uint8_t *p)) {
    uint32_t idx, flag, r, obj, chk, uvar4, bit, arg;
    uint16_t w0, w2;
    int32_t sres;

    CALL_CDECL(0x40cab0u);

    if (FIELD(uint8_t, p, 4) & 4u) return 0u;

    idx = (uint32_t)GAME_VAR(uint8_t, 0xa55c8a) - 0x7bu;
    if (idx > 5u) return 0u;

    switch (idx) {
    case 0:
        w2 = FIELD(uint16_t, p, 2);
        arg = (((uint32_t)w2 << 15) & 0xffffu) | 0x60u;
        CALL_CDECL(0x5b9170u, arg, 0u, 0u, 0u);
        return 100u;

    case 1:
        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        r = CALL_CDECL(0x40cab0u);
        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        CALL_CDECL(0x5ada20u, flag, r, 1u, 0u, 0u, 0xdu, flag);
        return 0x7bu;

    case 2:
        return 0x7cu;

    case 3:
        w0 = FIELD(uint16_t, p, 0);
        r = CALL_CDECL(0x4022e0u, (uint32_t)w0);
        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        CALL_CDECL(0x40c940u, flag, 6u, r, 0u);
        return 0x7du;

    case 4:
        return (GAME_VAR(uint32_t, 0xa558b4) != 0u) ? 0x7eu : 0u;

    case 5:
        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        r = CALL_CDECL(0x56a000u, flag);
        if (r == 0u) return 0u;

        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        r = CALL_CDECL(0x570b40u, flag);
        if (r == 0u) return 0u;

        w0 = FIELD(uint16_t, p, 0);
        obj = (uint32_t)(uint16_t)CALL_CDECL(0x4022e0u, (uint32_t)w0);
        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        chk = CALL_CDECL(0x599e30u, flag, obj, 0u);

        if (chk != 0u) {
            w2 = FIELD(uint16_t, p, 2);
            uvar4 = (chk & 0xffff0000u) | (uint32_t)(w2 & 1u);
            bit = (((GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3u) >> (uvar4 & 31u)) & 1u;
            if (bit == 0u) {
                CALL_CDECL(0x5bf800u, 0x2fu);
                CALL_CDECL(0x5bf9a0u, 1u, 0u);
                return 0x7fu;
            }

            flag = (uint32_t)(FIELD(uint16_t, p, 2) & 1u);
            w0 = FIELD(uint16_t, p, 0);
            arg = (chk & 0xffff0000u) | (uint32_t)w0;
            r = CALL_CDECL(0x5af5a0u, flag, arg, 0u);
            sres = (int32_t)r;
            return (sres < 0) ? 0u : 0x7du;
        } else {
            flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
            bit = (((GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3u) >> flag) & 1u;
            if (bit == 0u) {
                CALL_CDECL(0x5bf800u, 0x15u);
            }
            return 1u;
        }

    default:
        return 0u;
    }
}
