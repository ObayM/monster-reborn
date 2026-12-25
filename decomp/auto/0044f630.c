#include "../decomp.h"

/* constructor for a card-list/summon effect object; loads the shared list_card files on first use */
GAME_FN(0x44f630, THISCALL, uint32_t *, sub_44f630, (uint32_t *self, uint32_t param_2, uint16_t *param_3)) {
    uint8_t t1 = 0, t2 = 0;
    uint32_t s[4] = {0, 0, 0, 0};
    uint32_t C[4] = {0, 0, 0, 0};
    uint32_t A[4] = {0, 0, 0, 0};
    uint32_t B[4] = {0, 0, 0, 0};
    uint8_t *sub;
    uint32_t old;
    uint16_t w;
    uint64_t r;

    CALL(sub_45cf80, self, 1);
    self[4] = 0;
    self[9] = 0x5da888;
    old = GAME_VAR(uint32_t, 0x5f2ff0);
    GAME_VAR(uint32_t, 0x5f2ff0) = old + 1;
    if (old == 0) {
        uint32_t *p = (uint32_t *)CALL(new_54a1d0, 0x8c);
        if (p) {
            CALL(Ctor_413890, p);
            CALL(sub_486050, (uint8_t *)p + 0x7c, &t1);
            p[0] = 0x5da45c;
        } else {
            p = 0;
        }
        GAME_VAR(uint32_t *, 0x5f2ff8) = p;

        uint32_t *q = (uint32_t *)CALL(new_54a1d0, 0x8c);
        if (q) {
            CALL(Ctor_413890, q);
            CALL(sub_486050, (uint8_t *)q + 0x7c, &t2);
            q[0] = 0x5da45c;
        } else {
            q = 0;
        }
        GAME_VAR(uint32_t *, 0x5f2ff4) = q;

        {
            uint32_t *o = GAME_VAR(uint32_t *, 0x5f2ff8);
            CALL(String_Construct, s, (uint32_t)STR(0x5eb89c, "Mege/card/list_card.txt"), (uint32_t)&t2);
            CALL_THIS(((uint32_t *)o[0])[0], o, s[0], s[1], s[2], s[3]);
        }
        {
            uint32_t *o = GAME_VAR(uint32_t *, 0x5f2ff4);
            CALL(String_Construct, s, (uint32_t)STR(0x5eb884, "Mege/mini/list_card.txt"), (uint32_t)&t2);
            CALL_THIS(((uint32_t *)o[0])[0], o, s[0], s[1], s[2], s[3]);
        }
        {
            uint32_t *o = GAME_VAR(uint32_t *, 0x5f2ff8);
            uint32_t *e = (uint32_t *)CALL(sub_417f40, o, 0);
            CALL_THIS(((uint32_t *)e[0])[0x38 / 4], e, 0x5f2ffc, 0x5f3000);
        }
        {
            uint32_t *o = GAME_VAR(uint32_t *, 0x5f2ff4);
            uint32_t *e = (uint32_t *)CALL(sub_417f40, o, 0);
            CALL_THIS(((uint32_t *)e[0])[0x38 / 4], e, 0x5f3004, 0x5f3008);
        }
    }

    sub = (uint8_t *)(self + 10);
    CALL(sub_417f80, sub);
    CALL(sub_44c710, sub + 0x5c);
    *(uint32_t *)sub = 0x5da4b0;
    *(uint8_t *)(sub + 0x6c) = 0;
    *(uint32_t *)(sub + 0x78) = 0;
    *(uint32_t *)(sub + 0x74) = 0;
    *(uint32_t *)(sub + 0x70) = 0;
    *(uint8_t *)(sub + 0x7c) = (uint8_t)(uint32_t)param_3;
    CALL(RefString_Release, sub + 0x7c, 0);
    *(uint32_t *)sub = 0x5da45c;
    self[0] = 0x5db2d4;
    self[3] = 0x110;
    w = *param_3;
    /* returns edx:eax */
    r = CALL64(Place_GetScreenPos, (uint32_t)(w & 1), (uint32_t)((w >> 1) & 0x1f), (uint32_t)((w >> 6) & 0xff));
    self[5] = (uint32_t)r;
    self[6] = (uint32_t)(r >> 32);
    self[8] = param_2;
    *(uint16_t *)(self + 7) = *param_3;

    uint32_t a = CALL(String_Construct, A, (uint32_t)STR(0x5ebce0, "duel/effect/summon.txt"), (uint32_t)&param_3);
    uint32_t b = CALL(String_Construct, B, (uint32_t)STR(0x5eb5e0, "Mege/y/"), (uint32_t)&param_2);
    CALL(StrCopyAppend_40eed0, C, b, a);
    CALL_THIS(((uint32_t *)*(uint32_t *)sub)[0], sub, C[0], C[1], C[2], C[3]);
    CALL(RefString_Release, B, 1);
    CALL(RefString_Release, A, 1);
    return self;
}
