#include "../decomp.h"

/* initializes a card-list object and the one-time global card database resources */
GAME_FN(0x43d810, THISCALL, uint32_t, BanishEffect_Construct, (uint8_t *self, uint32_t param_2, uint16_t *param_3)) {
    uint32_t tmp[4];
    uint32_t str1[4];
    uint32_t str2[4];
    uint8_t alloc_bytes[4];
    uint32_t dummy2;
    uint32_t dummy3;
    uint32_t old;
    uint32_t obj1;
    uint32_t obj2;
    uint32_t ret1;
    uint32_t ret2;
    uint32_t vtable;
    uint32_t fn;

    alloc_bytes[0] = ORIG_STACK(uint8_t, 0x10);
    alloc_bytes[1] = ORIG_STACK(uint8_t, 0x11);
    alloc_bytes[2] = ORIG_STACK(uint8_t, 0x12);
    alloc_bytes[3] = ORIG_STACK(uint8_t, 0x13);
    dummy2 = param_2;
    dummy3 = (uint32_t)param_3;

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x1c) = ADDR(CardArt_Vtable);

    old = CardArt_Users;
    CardArt_Users = old + 1;
    if (old == 0) {
        obj1 = CALL(Mem_Alloc, 0x8c);
        if (obj1 != 0) {
            CALL(ImageList_Construct, (void *)obj1);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)obj1 + 0x7c, (void *)&alloc_bytes[0]);
            FIELD(uint32_t, (void *)obj1, 0) = ADDR(Layout_Vtable);
        }
        CardArt_FullList = (Layout *)(obj1);

        obj2 = CALL(Mem_Alloc, 0x8c);
        if (obj2 != 0) {
            CALL(ImageList_Construct, (void *)obj2);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)obj2 + 0x7c, (void *)&alloc_bytes[1]);
            FIELD(uint32_t, (void *)obj2, 0) = ADDR(Layout_Vtable);
        }

        CardArt_MiniList = (Layout *)(obj2);

        CALL(String_Construct, (uint8_t *)tmp, (const char *)STR(0x5eb89c, "Mege/card/list_card.txt"), (uint8_t *)&alloc_bytes[2]);
        obj1 = (uint32_t)CardArt_FullList;
        vtable = FIELD(uint32_t, (void *)obj1, 0);
        fn = FIELD(uint32_t, (void *)vtable, 0);
        CALL_THIS(fn, (void *)obj1, tmp[0], tmp[1], tmp[2], tmp[3]);

        CALL(String_Construct, (uint8_t *)tmp, (const char *)STR(0x5eb884, "Mege/mini/list_card.txt"), (uint8_t *)&alloc_bytes[3]);
        obj2 = (uint32_t)CardArt_MiniList;
        vtable = FIELD(uint32_t, (void *)obj2, 0);
        fn = FIELD(uint32_t, (void *)vtable, 0);
        CALL_THIS(fn, (void *)obj2, tmp[0], tmp[1], tmp[2], tmp[3]);

        obj1 = (uint32_t)CardArt_FullList;
        ret1 = CALL(ImageList_Get, (void *)obj1, 0);
        vtable = FIELD(uint32_t, (void *)ret1, 0);
        fn = FIELD(uint32_t, (void *)vtable, 0x38);
        CALL_THIS(fn, (void *)ret1, (void *)ADDR(CardArt_FullWidth), (void *)ADDR(CardArt_FullHeight));

        obj2 = (uint32_t)CardArt_MiniList;
        ret2 = CALL(ImageList_Get, (void *)obj2, 0);
        vtable = FIELD(uint32_t, (void *)ret2, 0);
        fn = FIELD(uint32_t, (void *)vtable, 0x38);
        CALL_THIS(fn, (void *)ret2, (void *)ADDR(CardArt_MiniWidth), (void *)ADDR(CardArt_MiniHeight));
    }

    CALL(ImageList_ConstructBase, self + 0x20);
    CALL(Vector_Construct, self + 0x7c);

    FIELD(uint32_t, self, 0x20) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, self, 0x8c) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint8_t, self, 0x9c) = (uint8_t)(uint32_t)param_3;
    CALL(String_Tidy, self + 0x9c, 0);
    FIELD(uint32_t, self, 0x20) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0) = ADDR(BanishEffect_Vtable);
    {
        uint16_t w1 = *param_3;
        FIELD(uint32_t, self, 0x14) = ((w1 & 0x8000u) != 0) ? param_2 : 0u;
    }
    {
        uint16_t w2 = *param_3;
        FIELD(uint16_t, self, 0x18) = w2;
    }
    FIELD(uint32_t, self, 0x10) = 0x40;

    ret1 = CALL(String_Construct, (uint8_t *)str1, (const char *)STR(0x5eba34, "duel/effect/exclusion.txt"), (void *)&dummy3);
    ret2 = CALL(String_Construct, (uint8_t *)str2, (const char *)STR(0x5eb5e0, "Mege/y/"), (void *)&dummy2);

    CALL(String_Concat, (uint8_t *)tmp, (void *)ret2, (void *)ret1);

    vtable = FIELD(uint32_t, self + 0x20, 0);
    fn = FIELD(uint32_t, (void *)vtable, 0);
    CALL_THIS(fn, self + 0x20, tmp[0], tmp[1], tmp[2], tmp[3]);

    CALL(String_Tidy, (uint8_t *)str2, 1);
    CALL(String_Tidy, (uint8_t *)str1, 1);

    FIELD(uint32_t, self, 0x0c) = 0x120;
    CALL(Sound_Play, 0x10000024u, 0);

    return (uint32_t)self;
}
