#include "../decomp.h"

/* Checks what action is available for a card in a duel (returns flag bits: 8, 4, 0x20, 2, ...) */
GAME_FN(0x5a0530, CDECLCALL, uint32_t, Duel_GetCardActionFlags_5a0530, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t ret = 0;
    uint32_t side = param_2 & 1;
    uint32_t off = param_3 * 0x90 + side * 0xd44;

    if (param_2 == (((uint8_t)~GAME_VAR(uint8_t, 0xa54e5c)) & 1)) {
        uint16_t buf[10];
        uint32_t d, v, r;
        if (CALL_CDECL(0x402690, param_1) == 0) return 0;
        if ((FIELD(uint8_t, 0xa55d7a, off) & 2) == 0) return 0;
        if (CALL_CDECL(0x568310, param_1 & 0xffff) == 0) return 0;
        buf[0] = (uint16_t)param_1;
        buf[1] = 0; buf[2] = 0; buf[3] = 0; buf[4] = 0;
        buf[5] = 0; buf[6] = 0; buf[7] = 0; buf[8] = 0; buf[9] = 0;
        d = FIELD(uint32_t, 0xa55d74, off);
        v = ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2;
        buf[1] = (uint16_t)((param_2 & 1) | ((0x2800 | (param_3 & 0x1f)) << 1));
        buf[2] = (uint16_t)((v << 5) & 0x1fe0);
        CALL_CDECL(0x45e240, 4);
        r = CALL_CDECL(0x57e490, buf, 0);
        if (r != 0) return 8;
        return 0;
    }

    switch ((GAME_VAR(uint8_t, 0xa577fa) >> 1) & 7) {
    case 1: {
        uint32_t id;
        if ((FIELD(uint8_t, 0xa55d7a, off) & 2) == 0) return 0;
        id = CALL_CDECL(0x4022e0, param_1) & 0xffff;
        if (id != 0x1a0 && id != 0x243) return 0;
        if (CALL_CDECL(0x57ec70, param_2, param_3, param_1 & 0xffff) != 0) return 8;
        return 0;
    }
    case 2:
    case 4: {
        uint32_t d = FIELD(uint32_t, 0xa55d74, off);
        uint32_t v = ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2;
        if (CALL_CDECL(0x56b440, param_1 & 0xffff, v) != 0) {
            if (param_2 == (GAME_VAR(uint32_t, 0xa54e5c) & 1)) {
                CALL_CDECL(0x45e240, 0x10);
            }
        } else if (CALL_CDECL(0x56b5a0, param_2, param_3) != 0) {
            uint32_t w = FIELD(uint16_t, 0xa55d7a, off);
            if (w & 2) {
                ret = (w & 1) ? 0x40 : 0x20;
            } else {
                if ((w & 1) == 0) ret = 0x20;
                if (CALL_CDECL(0x570a70, param_2) != 0) {
                    ret |= 2;
                    if (CALL_CDECL(0x5675f0, param_1) != 0) {
                        if (CALL_CDECL(0x570b40, param_2) == 0 || CALL_CDECL(0x569cb0, param_2) == 0) {
                            ret &= 0xfffd;
                        }
                    }
                }
            }
        }
        if ((FIELD(uint8_t, 0xa55d7a, off) & 2) != 0) {
            if (CALL_CDECL(0x5a0800, param_1, param_2, param_3) != 0) {
                return ret | 8;
            }
        }
        return ret;
    }
    case 3: {
        uint32_t mask = FIELD(uint16_t, 0xa55d70, side * 0xd44);
        if (((1u << (param_3 & 31)) & mask) == 0) {
            CALL_CDECL(0x45e240, 7);
            if (CALL_CDECL(0x56b730, param_2, param_3, 1) != 0) return 4;
        } else {
            CALL_CDECL(0x45e240, 8);
        }
        return 0;
    }
    }
    return 0;
}
