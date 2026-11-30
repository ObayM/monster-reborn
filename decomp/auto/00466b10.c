#include "../decomp.h"

/* Singleton-style init: refcount at 0x5f2ff0; on first use creates the two list objects, loads the card/mini list_card.txt names and registers them. Always stores param at this+4. */
static void MegeList_SetName_466b10(uint32_t *w, uint32_t b, const char *s) {
    uint32_t len = 0;
    uint32_t i;
    while (s[len]) len++;
    FIELD(uint8_t, w, 0) = (uint8_t)b;
    CALL_THIS(0x402850, w, 0);
    if ((uint8_t)CALL_THIS(0x402980, w, len, 1)) {
        char *d = (char *)w[1];
        for (i = 0; i < len; i++) d[i] = s[i];
        CALL_THIS(0x402960, w, len);
    }
}

GAME_FN(0x466b10, THISCALL, void, sub_466b10, (uint32_t *self, uint32_t param)) {
    uint32_t old;
    self[0] = 0x5da888;
    old = GAME_VAR(uint32_t, 0x5f2ff0);
    GAME_VAR(uint32_t, 0x5f2ff0) = old + 1;
    if (old != 0) {
        self[1] = param;
        return;
    }
    {
        uint8_t *p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x8c);
        uint8_t junk;
        uint32_t *q;
        uint32_t w[4];
        uint32_t *obj;
        uint32_t *e;
        uint32_t tmp;
        uint32_t *g8, *g4;

        if (p) {
            CALL_THIS(0x417f80, p);
            CALL_THIS(0x44c710, p + 0x5c);
            FIELD(uint32_t, p, 0) = 0x5da4b0;
            FIELD(uint8_t, p, 0x6c) = 0;
            FIELD(uint32_t, p, 0x78) = 0;
            FIELD(uint32_t, p, 0x74) = 0;
            FIELD(uint32_t, p, 0x70) = 0;
            CALL_THIS(0x486050, p + 0x7c, &junk);
            FIELD(uint32_t, p, 0) = 0x5da45c;
        } else {
            p = 0;
        }
        GAME_VAR(uint8_t *, 0x5f2ff8) = p;

        q = (uint32_t *)CALL_CDECL(0x54a1d0, 0x8c);
        if (q) {
            uint8_t *c;
            CALL_THIS(0x413890, q);
            c = (uint8_t *)q + 0x7c;
            *c = (uint8_t)param;
            CALL_THIS(0x402850, c, 0);
            q[0] = 0x5da45c;
        } else {
            q = 0;
        }
        GAME_VAR(uint32_t *, 0x5f2ff4) = q;

        MegeList_SetName_466b10(w, param, (const char *)0x5eb89c);
        g8 = GAME_VAR(uint32_t *, 0x5f2ff8);
        CALL_THIS(((uint32_t *)*g8)[0], g8, w[0], w[1], w[2], w[3]);

        MegeList_SetName_466b10(w, param, (const char *)0x5eb884);
        g4 = GAME_VAR(uint32_t *, 0x5f2ff4);
        CALL_THIS(((uint32_t *)*g4)[0], g4, w[0], w[1], w[2], w[3]);

        obj = (uint32_t *)CALL_THIS(0x417f40, GAME_VAR(uint32_t *, 0x5f2ff8), 0);
        CALL_THIS(((uint32_t *)*obj)[0x38 / 4], obj, 0x5f2ffc, 0x5f3000);

        e = GAME_VAR(uint32_t *, 0x5f2ff4);
        tmp = 0;
        {
            uint32_t *m = (uint32_t *)e[0x50 / 4];
            CALL_THIS(((uint32_t *)*m)[0], m, &tmp);
        }
        CALL_THIS(((uint32_t *)*e)[8 / 4], e, *(volatile uint32_t *)&tmp, 0xffffffff);
        ((uint32_t *)e[0x28 / 4])[*(volatile uint32_t *)&tmp] = 0;
        {
            uint32_t *m = *(uint32_t **)((uint8_t *)e[0x60 / 4] + *(volatile uint32_t *)&tmp * 8 + 4);
            CALL_THIS(((uint32_t *)*m)[0x38 / 4], m, 0x5f3004, 0x5f3008);
        }
        self[1] = param;
    }
}
