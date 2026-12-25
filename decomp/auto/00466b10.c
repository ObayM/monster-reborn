#include "../decomp.h"

/* assigns a path string into a stack-resident ref-string buffer */
static void AssignPath_466b10(uint8_t *buf, uint32_t b, const char *src) {
    uint32_t len = 0;
    uint32_t i;
    uint8_t *dst;

    buf[0] = (uint8_t)b;
    CALL(String_Tidy, buf, 0);

    while (src[len] != '\0') len++;
    if ((uint8_t)CALL(String_Reserve, buf, len, 1) != 0) {
        dst = *(uint8_t **)(buf + 4);
        for (i = 0; i < len; i++) {
            dst[i] = (uint8_t)src[i];
        }
        CALL(String_SetLength, buf, len);
    }
}

/* one-time singleton setup; always stores param at self+4 */
GAME_FN(0x466b10, THISCALL, void, CardSprite_Construct, (uint32_t *self, uint32_t param)) {
    uint32_t byval[4];
    uint32_t old;
    uint8_t alloc;
    uint8_t *buf = (uint8_t *)byval;
    uint32_t *p, *q, *obj, *e, *m, *m2, *arr28, *arr60, *g8, *g4;
    uint8_t *pb, *qb;
    uint32_t idx, v0, v1, v2, v3;
    uint32_t *tmp;

    self[0] = ADDR(CardArt_Vtable);
    old = CardArt_Users;
    CardArt_Users = old + 1;
    if (old != 0) {
        self[1] = param;
        return;
    }

    p = (uint32_t *)CALL(Mem_Alloc, 0x8c);
    if (p != 0) {
        pb = (uint8_t *)p;
        CALL(ImageList_ConstructBase, p);
        CALL(Vector_Construct, pb + 0x5c);
        *(uint32_t *)(pb + 0x00) = ADDR(ImageList_Vtable);
        *(uint8_t *)(pb + 0x6c) = 0;
        *(uint32_t *)(pb + 0x78) = 0;
        *(uint32_t *)(pb + 0x74) = 0;
        *(uint32_t *)(pb + 0x70) = 0;
        CALL(Vector_ConstructWithAlloc, pb + 0x7c, &alloc);
        *(uint32_t *)(pb + 0x00) = ADDR(Layout_Vtable);
    }
    GAME_VAR(uint32_t *, ADDR(CardArt_FullList)) = p;

    q = (uint32_t *)CALL(Mem_Alloc, 0x8c);
    if (q != 0) {
        qb = (uint8_t *)q;
        CALL(ImageList_Construct, q);
        qb[0x7c] = (uint8_t)param;
        CALL(String_Tidy, qb + 0x7c, 0);
        *(uint32_t *)(qb + 0x00) = ADDR(Layout_Vtable);
    }
    GAME_VAR(uint32_t *, ADDR(CardArt_MiniList)) = q;

    AssignPath_466b10(buf, param, (const char *)STR(0x5eb89c, "Mege/card/list_card.txt"));
    g8 = GAME_VAR(uint32_t *, ADDR(CardArt_FullList));
    v0 = *(uint32_t *)(buf + 0);
    v1 = *(uint32_t *)(buf + 4);
    v2 = *(uint32_t *)(buf + 8);
    v3 = *(uint32_t *)(buf + 12);
    CALL_THIS(((uint32_t *)*g8)[0], g8, v0, v1, v2, v3);

    AssignPath_466b10(buf, param, (const char *)STR(0x5eb884, "Mege/mini/list_card.txt"));
    g4 = GAME_VAR(uint32_t *, ADDR(CardArt_MiniList));
    v0 = *(uint32_t *)(buf + 0);
    v1 = *(uint32_t *)(buf + 4);
    v2 = *(uint32_t *)(buf + 8);
    v3 = *(uint32_t *)(buf + 12);
    CALL_THIS(((uint32_t *)*g4)[0], g4, v0, v1, v2, v3);

    obj = (uint32_t *)CALL(ImageList_Get, GAME_VAR(uint32_t *, ADDR(CardArt_FullList)), 0);
    CALL_THIS(((uint32_t *)*obj)[0x38 / 4], obj, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

    e = GAME_VAR(uint32_t *, ADDR(CardArt_MiniList));
    uint32_t slot = 0;
    tmp = &slot;
    m = (uint32_t *)e[0x50 / 4];
    CALL_THIS(((uint32_t *)*m)[0], m, tmp);

    CALL_THIS(((uint32_t *)*e)[8 / 4], e, *tmp, 0xffffffffu);
    idx = *tmp;
    arr28 = (uint32_t *)e[0x28 / 4];
    arr28[idx] = 0;
    arr60 = (uint32_t *)e[0x60 / 4];
    m2 = *(uint32_t **)((uint8_t *)arr60 + idx * 8 + 4);
    CALL_THIS(((uint32_t *)*m2)[0x38 / 4], m2, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));

    self[1] = param;
}
