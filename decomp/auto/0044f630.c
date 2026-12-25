#include "../decomp.h"

/* constructor for a card-list/summon effect object; loads the shared list_card files on first use */
GAME_FN(0x44f630, THISCALL, uint32_t *, SummonEffect_Construct, (uint32_t *self, uint32_t param_2, uint16_t *param_3)) {
    uint8_t t1 = 0, t2 = 0;
    uint32_t s[4] = {0, 0, 0, 0};
    uint32_t C[4] = {0, 0, 0, 0};
    uint32_t A[4] = {0, 0, 0, 0};
    uint32_t B[4] = {0, 0, 0, 0};
    uint8_t *sub;
    uint32_t old;
    uint16_t w;
    uint64_t r;

    CALL(ScreenObject_Construct, self, 1);
    self[4] = 0;
    self[9] = ADDR(CardArt_Vtable);
    old = CardArt_Users;
    CardArt_Users = old + 1;
    if (old == 0) {
        uint32_t *p = (uint32_t *)CALL(Mem_Alloc, 0x8c);
        if (p) {
            CALL(ImageList_Construct, p);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)p + 0x7c, &t1);
            p[0] = ADDR(Layout_Vtable);
        } else {
            p = 0;
        }
        GAME_VAR(uint32_t *, ADDR(CardArt_FullList)) = p;

        uint32_t *q = (uint32_t *)CALL(Mem_Alloc, 0x8c);
        if (q) {
            CALL(ImageList_Construct, q);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)q + 0x7c, &t2);
            q[0] = ADDR(Layout_Vtable);
        } else {
            q = 0;
        }
        GAME_VAR(uint32_t *, ADDR(CardArt_MiniList)) = q;

        {
            uint32_t *o = GAME_VAR(uint32_t *, ADDR(CardArt_FullList));
            CALL(String_Construct, s, (uint32_t)STR(0x5eb89c, "Mege/card/list_card.txt"), (uint32_t)&t2);
            CALL_THIS(((uint32_t *)o[0])[0], o, s[0], s[1], s[2], s[3]);
        }
        {
            uint32_t *o = GAME_VAR(uint32_t *, ADDR(CardArt_MiniList));
            CALL(String_Construct, s, (uint32_t)STR(0x5eb884, "Mege/mini/list_card.txt"), (uint32_t)&t2);
            CALL_THIS(((uint32_t *)o[0])[0], o, s[0], s[1], s[2], s[3]);
        }
        {
            uint32_t *o = GAME_VAR(uint32_t *, ADDR(CardArt_FullList));
            uint32_t *e = (uint32_t *)CALL(ImageList_Get, o, 0);
            CALL_THIS(((uint32_t *)e[0])[0x38 / 4], e, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));
        }
        {
            uint32_t *o = GAME_VAR(uint32_t *, ADDR(CardArt_MiniList));
            uint32_t *e = (uint32_t *)CALL(ImageList_Get, o, 0);
            CALL_THIS(((uint32_t *)e[0])[0x38 / 4], e, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
        }
    }

    sub = (uint8_t *)(self + 10);
    CALL(ImageList_ConstructBase, sub);
    CALL(Vector_Construct, sub + 0x5c);
    *(uint32_t *)sub = ADDR(ImageList_Vtable);
    *(uint8_t *)(sub + 0x6c) = 0;
    *(uint32_t *)(sub + 0x78) = 0;
    *(uint32_t *)(sub + 0x74) = 0;
    *(uint32_t *)(sub + 0x70) = 0;
    *(uint8_t *)(sub + 0x7c) = (uint8_t)(uint32_t)param_3;
    CALL(String_Tidy, sub + 0x7c, 0);
    *(uint32_t *)sub = ADDR(Layout_Vtable);
    self[0] = ADDR(SummonEffect_Vtable);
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
    CALL(String_Concat, C, b, a);
    CALL_THIS(((uint32_t *)*(uint32_t *)sub)[0], sub, C[0], C[1], C[2], C[3]);
    CALL(String_Tidy, B, 1);
    CALL(String_Tidy, A, 1);
    return self;
}
