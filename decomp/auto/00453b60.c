#include "../decomp.h"

/* constructs and initializes the file-backed game resource object */
GAME_FN(0x453b60, THISCALL, uint8_t *, ExodiaEffect_Construct, (uint8_t *self))
{
    uint32_t byval[4] = {0};
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t old;
    uint32_t r1, r2, ptr1, ptr2;
    uint32_t obj, vt, node;
    uint32_t a0, a1, a2, a3;
    uint32_t ret1, ret2;
    uint32_t p;
    uint32_t ga;
    uint32_t v;

    *(uint32_t *)(gf + 0x18) = (uint32_t)self;
    CALL(ScreenObject_Construct, self, 2);

    *(uint32_t *)(self + 0x10) = 0xfffffffc;
    *(uint8_t *)(self + 0x14) = 1;
    *(uint32_t *)(gf + 0x14) = (uint32_t)(self + 0x18);
    CALL(ImageList_ConstructBase, self + 0x18);

    CALL(Vector_Construct, self + 0x74);

    *(uint32_t *)(self + 0x18) = ADDR(ImageList_Vtable);
    *(uint8_t *)(self + 0x84) = 0;
    *(uint32_t *)(self + 0x90) = 0;
    *(uint32_t *)(self + 0x8c) = 0;
    *(uint32_t *)(self + 0x88) = 0;
    v = ORIG_STACK(uint8_t, 0x10);
    *(uint8_t *)(self + 0x94) = (uint8_t)v;
    CALL(String_Tidy, self + 0x94, 0);

    *(uint32_t *)(self + 0x18) = ADDR(Layout_Vtable);
    *(uint32_t *)(self + 0xa4) = ADDR(CardArt_Vtable);

    old = CardArt_Users;
    CardArt_Users = old + 1;

    if (old == 0) {
        r1 = CALL(Mem_Alloc, 0x8c);
        *(uint32_t *)(gf + 0x14) = r1;
        ptr1 = 0;
        if (r1 != 0) {
            CALL(ImageList_Construct, (uint8_t *)r1);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)(r1 + 0x7c), gf + 0x10);
            *(uint32_t *)r1 = ADDR(Layout_Vtable);
            ptr1 = r1;
        }
        CardArt_FullList = (Layout *)(ptr1);

        r2 = CALL(Mem_Alloc, 0x8c);
        *(uint32_t *)(gf + 0x14) = r2;
        ptr2 = 0;
        if (r2 != 0) {
            ptr2 = CALL(Layout_Construct, (uint8_t *)r2);
        }
        CardArt_MiniList = (Layout *)(ptr2);

        *(uint32_t *)(gf + 0x14) = (uint32_t)((uint8_t *)byval);
        CALL(String_Construct, (uint8_t *)((uint8_t *)byval), (const char *)STR(0x5eb89c, "Mege/card/list_card.txt"), gf + 0x11);
        obj = (uint32_t)CardArt_FullList;
        vt = *(uint32_t *)obj;
        a0 = *(uint32_t *)((uint8_t *)byval);
        a1 = *(uint32_t *)((uint8_t *)byval + 4);
        a2 = *(uint32_t *)((uint8_t *)byval + 8);
        a3 = *(uint32_t *)((uint8_t *)byval + 12);
        CALL_THIS(*(uint32_t *)vt, (uint8_t *)obj, a0, a1, a2, a3);

        *(uint32_t *)(gf + 0x14) = (uint32_t)((uint8_t *)byval);
        CALL(String_Construct, (uint8_t *)((uint8_t *)byval), (const char *)STR(0x5eb884, "Mege/mini/list_card.txt"), gf + 0x12);
        obj = (uint32_t)CardArt_MiniList;
        vt = *(uint32_t *)obj;
        a0 = *(uint32_t *)((uint8_t *)byval);
        a1 = *(uint32_t *)((uint8_t *)byval + 4);
        a2 = *(uint32_t *)((uint8_t *)byval + 8);
        a3 = *(uint32_t *)((uint8_t *)byval + 12);
        CALL_THIS(*(uint32_t *)vt, (uint8_t *)obj, a0, a1, a2, a3);

        obj = CALL(ImageList_Get, (uint8_t *)(uint32_t)CardArt_FullList, 0);
        vt = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(vt + 0x38), (uint8_t *)obj, (uint32_t *)0x5f2ffc, (uint32_t *)0x5f3000);

        obj = CALL(ImageList_Get, (uint8_t *)(uint32_t)CardArt_MiniList, 0);
        vt = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(vt + 0x38), (uint8_t *)obj, (uint32_t *)0x5f3004, (uint32_t *)0x5f3008);
    }

    p = (uint32_t)(self + 0xa8);
    *(uint32_t *)(gf + 0x1c) = p;
    CALL(Vector_ConstructWithAlloc, self + 0xac, gf + 0x13);

    *(uint32_t *)p = ADDR(ObjectList_Vtable);
    *(uint32_t *)(gf + 0x14) = p;
    node = CALL(DwordMap_InsertUnique, (uint32_t *)0x5f3328, (uint32_t *)(gf + 0x28), (uint32_t *)(gf + 0x14));

    *(uint32_t *)(gf + 0x20) = *(uint32_t *)node;
    *(uint32_t *)(gf + 0x24) = *(uint32_t *)(node + 4);
    CALL(Pair_SetValueFlag, gf + 0x30, (uint32_t *)(gf + 0x20), (uint32_t *)(gf + 0x24));

    *(uint32_t *)self = ADDR(ExodiaEffect_Vtable);

    ga = DuelTransition_Instance;
    if (ga != 0 && *(uint8_t *)(ga + 4) == 0) {
        *(uint8_t *)(ga + 5) = 1;
        *(uint32_t *)(ga + 8) = 0;
        *(uint32_t *)(ga + 0x10) = 0x20;
    }

    ret1 = CALL(String_Construct, (uint8_t *)(gf + 0x48), (const char *)STR(0x5ebde0, "duel/exodia/exodia.txt"), gf + 0x12);
    ret2 = CALL(String_Construct, (uint8_t *)(gf + 0x38), (const char *)STR(0x5eb5e0, "Mege/y/"), gf + 0x11);

    *(uint32_t *)(gf + 0x1c) = (uint32_t)((uint8_t *)byval);
    CALL(String_Concat, (uint8_t *)((uint8_t *)byval), ret2, ret1);

    vt = *(uint32_t *)(self + 0x18);
    a0 = *(uint32_t *)((uint8_t *)byval);
    a1 = *(uint32_t *)((uint8_t *)byval + 4);
    a2 = *(uint32_t *)((uint8_t *)byval + 8);
    a3 = *(uint32_t *)((uint8_t *)byval + 12);
    CALL_THIS(*(uint32_t *)vt, self + 0x18, a0, a1, a2, a3);

    CALL(String_Tidy, gf + 0x38, 1);
    CALL(String_Tidy, gf + 0x48, 1);

    return self;
}
