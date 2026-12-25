#include "../decomp.h"

/* constructor for a card-list/effect object, initializing shared global lists once and local string tables */
GAME_FN(0x4520e0, THISCALL, uint32_t, FusionEffect_Construct, (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5)) {
    uint32_t byval[4], sa[4], sb[4];
    uint8_t *tmp = (uint8_t *)byval;
    uint8_t *strB = (uint8_t *)sb;
    uint8_t *strA = (uint8_t *)sa;
    uint8_t allocs[3];
    uint8_t *alloc11 = &allocs[0];
    uint8_t *alloc12 = &allocs[1];
    uint8_t *alloc13 = &allocs[2];

    CALL(ScreenObject_Construct, self, 2);

    *(uint32_t *)(self + 0x14) = 0;
    *(uint32_t *)(self + 0x18) = 0;
    *(uint32_t *)(self + 0x34) = ADDR(CardArt_Vtable);

    uint32_t old = CardArt_Users;
    CardArt_Users = old + 1;

    if (old == 0) {
        uint32_t pa = CALL(Mem_Alloc, 0x8c);
        if (pa != 0) {
            CALL(ImageList_Construct, (uint8_t *)pa);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)(pa + 0x7c), (uint32_t)alloc11);
            *(uint32_t *)pa = ADDR(Layout_Vtable);
        } else {
            pa = 0;
        }
        CardArt_FullList = (Layout *)(pa);

        uint32_t pbraw = CALL(Mem_Alloc, 0x8c);
        uint32_t pb;
        if (pbraw != 0) {
            pb = CALL(Layout_Construct, (uint8_t *)pbraw);
        } else {
            pb = 0;
        }
        CardArt_MiniList = (Layout *)(pb);

        tmp[0] = (uint8_t)arg1;
        CALL(String_Tidy, tmp, 0);

        uint32_t n = 0;
        while (((const uint8_t *)STR(0x5eb89c, "Mege/card/list_card.txt"))[n] != 0) {
            n++;
        }
        CALL(String_AssignN, tmp, (uint32_t)STR(0x5eb89c, "Mege/card/list_card.txt"), n);

        uint32_t oa = (uint32_t)CardArt_FullList;
        uint32_t vta = *(uint32_t *)oa;
        uint32_t t0 = ((uint32_t *)tmp)[0];
        uint32_t t1 = ((uint32_t *)tmp)[1];
        uint32_t t2 = ((uint32_t *)tmp)[2];
        uint32_t t3 = ((uint32_t *)tmp)[3];
        CALL_THIS(*(uint32_t *)vta, (uint8_t *)oa, t0, t1, t2, t3);

        CALL(String_Construct, tmp, (uint32_t)STR(0x5eb884, "Mege/mini/list_card.txt"), (uint32_t)alloc12);

        uint32_t ob = (uint32_t)CardArt_MiniList;
        uint32_t vtb = *(uint32_t *)ob;
        t0 = ((uint32_t *)tmp)[0];
        t1 = ((uint32_t *)tmp)[1];
        t2 = ((uint32_t *)tmp)[2];
        t3 = ((uint32_t *)tmp)[3];
        CALL_THIS(*(uint32_t *)vtb, (uint8_t *)ob, t0, t1, t2, t3);

        uint32_t r1 = CALL(ImageList_Get, (uint8_t *)(uint32_t)CardArt_FullList, 0);
        uint32_t vr1 = *(uint32_t *)r1;
        CALL_THIS(*(uint32_t *)(vr1 + 0x38), (uint8_t *)r1, (uint32_t)ADDR(CardArt_FullWidth), (uint32_t)ADDR(CardArt_FullHeight));

        uint32_t r2 = CALL(ImageList_Get, (uint8_t *)(uint32_t)CardArt_MiniList, 0);
        uint32_t vr2 = *(uint32_t *)r2;
        CALL_THIS(*(uint32_t *)(vr2 + 0x38), (uint8_t *)r2, (uint32_t)ADDR(CardArt_MiniWidth), (uint32_t)ADDR(CardArt_MiniHeight));
    }

    uint8_t *esi = self + 0x38;
    CALL(ImageList_ConstructBase, esi);
    CALL(Vector_Construct, esi + 0x5c);
    *(uint32_t *)esi = ADDR(ImageList_Vtable);
    *(uint8_t *)(esi + 0x6c) = 0;
    *(uint32_t *)(esi + 0x78) = 0;
    *(uint32_t *)(esi + 0x74) = 0;
    *(uint32_t *)(esi + 0x70) = 0;
    CALL(Vector_ConstructWithAlloc, esi + 0x7c, (uint32_t)alloc12);
    *(uint32_t *)esi = ADDR(Layout_Vtable);

    *(uint32_t *)self = ADDR(FusionEffect_Vtable);
    uint32_t retA = CALL(String_Construct, strA, (uint32_t)STR(0x5ebd98, "duel/effect/fusion.txt"), (uint32_t)alloc11);
    uint32_t retB = CALL(String_Construct, strB, (uint32_t)STR(0x5eb5e0, "Mege/y/"), (uint32_t)alloc13);

    CALL(String_Concat, (uint32_t)tmp, retB, retA);

    uint32_t vte = *(uint32_t *)esi;
    uint32_t e0 = ((uint32_t *)tmp)[0];
    uint32_t e1 = ((uint32_t *)tmp)[1];
    uint32_t e2 = ((uint32_t *)tmp)[2];
    uint32_t e3 = ((uint32_t *)tmp)[3];
    CALL_THIS(*(uint32_t *)vte, esi, e0, e1, e2, e3);

    CALL(String_Tidy, strB, 1);
    CALL(String_Tidy, strA, 1);

    int32_t idx = 0;
    uint32_t vtl = *(uint32_t *)esi;
    int32_t count = (int32_t)CALL_THIS(*(uint32_t *)(vtl + 0x24), esi);
    if (count > 0) {
        do {
            uint32_t vt2 = *(uint32_t *)esi;
            CALL_THIS(*(uint32_t *)(vt2 + 8), esi, (uint32_t)idx, 0xffffffffu);
            idx++;
            uint32_t vt3 = *(uint32_t *)esi;
            count = (int32_t)CALL_THIS(*(uint32_t *)(vt3 + 0x24), esi);
        } while (idx < count);
    }

    *(volatile uint32_t *)(self + 0x10) = arg1;
    *(volatile uint32_t *)(self + 0x24) = arg2;
    *(volatile uint32_t *)(self + 0x20) = (arg5 != 0) ? 3u : 2u;
    *(volatile uint32_t *)(self + 0x28) = arg3;
    *(volatile uint32_t *)(self + 0x2c) = arg4;
    *(volatile uint32_t *)(self + 0x30) = arg5;

    uint32_t g = DuelTransition_Instance;
    if (g != 0 && *(uint8_t *)(g + 4) == 0) {
        *(uint8_t *)(g + 5) = 1;
        uint32_t g2 = DuelTransition_Instance;
        *(uint32_t *)(g2 + 8) = 0;
        uint32_t g3 = DuelTransition_Instance;
        *(uint32_t *)(g3 + 0x10) = 0x20;
    }

    return (uint32_t)self;
}
