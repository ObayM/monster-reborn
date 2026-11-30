#include "../decomp.h"

/* checks whether a card slot can be used/summoned; returns 1 if allowed, 0 otherwise (and may emit a message code) */
GAME_FN(0x57e880, CDECLCALL, uint32_t, Card_CheckUsable_57e880, (uint16_t *p, uint16_t *q)) {
    uint32_t w1 = p[1];
    uint32_t esi = ((w1 >> 14) & 1) ^ (w1 & 1);
    int32_t a, b;
    uint32_t id, v;

    if (q != NULL) {
        a = (int32_t)CALL_CDECL(0x57e0c0, (uint32_t)p[0]);
        b = (int32_t)CALL_CDECL(0x57e0c0, (uint32_t)q[0]);
        if (a < b) return 0;
        a = (int32_t)CALL_CDECL(0x57e0c0, (uint32_t)p[0]);
        if (a < 2) return 0;
        if (CALL_CDECL(0x57ea00, w1 & 1, (w1 >> 1) & 0x1f) != 0) return 0;
        goto lab_9a5;
    }

    a = (int32_t)CALL_CDECL(0x57e0c0, (uint32_t)p[0]);
    if (a >= 2) goto lab_9a5;

    if ((p[1] & 0xfc0) != 0) {
        if (CALL_CDECL(0x402690, (uint32_t)p[0]) == 0) goto lab_988;
        if ((((uint8_t)p[1]) & 0x3e) == 0x16) goto lab_988;
    }

    id = CALL_CDECL(0x4022e0, (uint32_t)p[0]) & 0xffff;
    if ((int32_t)id > 0x428) {
        if (id == 0x489) goto lab_9a5;
    } else {
        if (id == 0x428 || id == 0x1a0 || id == 0x243) goto lab_9a5;
    }

    v = GAME_VAR(uint16_t, 0xa577fa);
    if ((v & 1) != esi) goto lab_988;
    v &= 0xe;
    if (v == 4 || v == 8) goto lab_9a5;

lab_988:
    if (esi != (GAME_VAR(uint32_t, 0xa54e5c) & 1)) return 0;
    CALL_CDECL(0x45e240, 0x16);
    return 0;

lab_9a5:
    if ((GAME_VAR(uint8_t, 0xa577ec) & 1) != 0) {
        if (CALL_CDECL(0x5683f0, (uint32_t)p[0], (w1 >> 6) & 0x3f) == 0) {
            if (esi == (GAME_VAR(uint32_t, 0xa54e5c) & 1)) {
                CALL_CDECL(0x45e240, 0x15);
            }
            return 0;
        }
    }
    return 1;
}
