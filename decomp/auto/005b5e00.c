#include "../decomp.h"

static uint32_t CardVal_5b5e00(uint32_t e) {
    return ((e >> 12) & 1) + ((e >> 24) & 0x7f) * 2;
}

static void Finish1_5b5e00(uint32_t id, uint32_t player, int32_t i, uint32_t *p) {
    uint32_t v, c;
    GAME_VAR(uint16_t, 0xa57808) &= 0xff;
    GAME_VAR(uint16_t, 0xa57802) = (uint16_t)id;
    v = CardVal_5b5e00(*p);
    GAME_VAR(uint16_t, 0xa5780e) ^= (uint16_t)((v ^ GAME_VAR(uint8_t, 0xa5780e)) & 0xff);
    c = ((player & 1) << 8) | GAME_VAR(uint8_t, 0xa5780a);
    c ^= (uint32_t)((i / 5) * 5) << 9;
    GAME_VAR(uint16_t, 0xa5780a) = (uint16_t)c;
    GAME_VAR(uint16_t, 0xa5780c) ^= (uint16_t)(((uint32_t)(i % 5) ^ GAME_VAR(uint8_t, 0xa5780c)) & 0xff);
    GAME_VAR(uint16_t, 0xa57804) = (uint16_t)((GAME_VAR(uint32_t, 0xa57804) & 0xff9f) | 0x1e);
}

/* builds a request for a card and invokes the request's callback; records the result in the 0xa578xx state block */
GAME_FN(0x5b5e00, CDECLCALL, uint32_t, sub_5b5e00, (uint32_t player, uint8_t *req)) {
    uint16_t w[10];
    uint32_t id, off, i, e;
    uint32_t *p;
    int32_t idx;
    int k;

    id = CALL_CDECL(0x402460, (uint32_t)*(uint16_t *)req) & 0xffff;
    if (CALL_CDECL(0x598c40, player, 5, id) != 0)
        return 0;

    off = (player & 1) * 0xd44;

    if (CALL_CDECL(0x402690, id) != 0) {
        for (i = 0; (int32_t)i <= 4; i++) {
            p = (uint32_t *)(0xa55d74 + off + i * 0x90);
            e = *p;
            if ((e & 0xfff) == id && (FIELD(uint8_t, p, 6) & 2)) {
                for (k = 0; k < 10; k++) w[k] = 0;
                w[0] = (uint16_t)id;
                w[1] = (uint16_t)((player & 1) | ((i & 0x1f) << 1) | 0x1000);
                w[2] = (uint16_t)((CardVal_5b5e00(e) << 5) & 0x1fe0);
                if (CALL_CDECL(0x57e490, w, 0) != 0 &&
                    CALL_CDECL(FIELD(uint32_t, req, 4), w, 0) != 0) {
                    Finish1_5b5e00(id, player, (int32_t)i, (uint32_t *)(0xa55d74 + off + i * 0x90));
                    return 1;
                }
            }
        }
        return 0;
    }

    for (i = 5; (int32_t)i <= 10; i++) {
        p = (uint32_t *)(0xa55d74 + off + i * 0x90);
        e = *p;
        if ((e & 0xfff) == id) {
            for (k = 0; k < 10; k++) w[k] = 0;
            w[0] = (uint16_t)id;
            w[1] = (uint16_t)((player & 1) | ((i & 0x1f) << 1));
            w[2] = (uint16_t)((CardVal_5b5e00(e) << 5) & 0x1fe0);
            if (CALL_CDECL(0x57e160, w, player, player, i) != 0 &&
                CALL_CDECL(FIELD(uint32_t, req, 4), w, 0) != 0) {
                Finish1_5b5e00(id, player, (int32_t)i, (uint32_t *)(0xa55d74 + off + i * 0x90));
                return 1;
            }
        }
    }

    idx = (int32_t)CALL_CDECL(0x56d340, player, (uint32_t)*(uint16_t *)req);
    if (idx < 0)
        return 0;

    {
        uint32_t pl = player & 1;
        uint32_t *q = (uint32_t *)(0xa56434 + (pl * 0x351 + (uint32_t)idx) * 4);
        uint32_t v, c;
        for (k = 0; k < 10; k++) w[k] = 0;
        w[0] = (uint16_t)id;
        w[1] = (uint16_t)(pl | 0x16);
        w[2] = (uint16_t)((CardVal_5b5e00(*q) << 5) & 0x1fe0);
        if (CALL_CDECL(0x57e220, w, player, (uint32_t)idx) == 0)
            return 0;
        if (CALL_CDECL(FIELD(uint32_t, req, 4), w, 0) == 0)
            return 0;

        GAME_VAR(uint16_t, 0xa57808) &= 0xff;
        GAME_VAR(uint16_t, 0xa57802) = (uint16_t)id;
        v = CardVal_5b5e00(*q);
        GAME_VAR(uint16_t, 0xa5780e) ^= (uint16_t)((v ^ GAME_VAR(uint8_t, 0xa5780e)) & 0xff);
        GAME_VAR(uint16_t, 0xa5780c) ^= (uint16_t)(((uint32_t)idx ^ GAME_VAR(uint8_t, 0xa5780c)) & 0xff);
        c = ((pl | 0x16) << 8) | GAME_VAR(uint8_t, 0xa5780a);
        GAME_VAR(uint16_t, 0xa5780a) = (uint16_t)c;
        GAME_VAR(uint16_t, 0xa57804) = (uint16_t)((GAME_VAR(uint32_t, 0xa57804) & 0xff9f) | 0x1e);
        return 1;
    }
}
