#include "../decomp.h"

/* constructs the global game state object and its many subobjects */
GAME_FN(0x483da0, THISCALL, uint32_t, DeckEdit_Construct, (uint8_t *self)) {
    uint8_t alloc_storage[2];
    uint32_t tmp[4];

    FIELD(uint8_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(Screen_Vtable);
    CALL(ImageList_ConstructBase, self + 0x10);
    CALL(Vector_Construct, self + 0x6c);
    FIELD(uint32_t, self, 0x10) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x88) = 0;
    FIELD(uint32_t, self, 0x84) = 0;
    FIELD(uint32_t, self, 0x80) = 0;

    alloc_storage[0] = ORIG_STACK(uint8_t, 0x12);
    alloc_storage[1] = ORIG_STACK(uint8_t, 0x13);
    CALL(Vector_ConstructWithAlloc, self + 0x8c, &alloc_storage[0]);
    FIELD(uint32_t, self, 0x10) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

    uint32_t old = CardArt_Users;
    CardArt_Users = old + 1;
    if (old == 0) {
        uint32_t p = CALL(Mem_Alloc, 0x8c);
        uint32_t o;
        if (p == 0) {
            o = 0;
        } else {
            o = CALL(Layout_Construct, p);
        }
        CardArt_FullList = (Layout *)(o);

        p = CALL(Mem_Alloc, 0x8c);
        if (p == 0) {
            o = 0;
        } else {
            o = CALL(Layout_Construct, p);
        }
        CardArt_MiniList = (Layout *)(o);

        *(uint8_t *)tmp = alloc_storage[0];
        CALL(String_Tidy, (uint8_t *)tmp, 0);

        const uint8_t *path1 = (const uint8_t *)STR(0x5eb89c, "Mege/card/list_card.txt");
        uint32_t len = 0;
        while (path1[len] != 0) {
            len++;
        }
        CALL(String_AssignN, (uint8_t *)tmp, path1, len);

        uint32_t obj1 = (uint32_t)CardArt_FullList;
        uint32_t vt1 = *(uint32_t *)obj1;
        uint32_t fn1 = *(uint32_t *)vt1;
        CALL_THIS(fn1, obj1, tmp[0], tmp[1], tmp[2], tmp[3]);

        CALL(String_Construct, (uint8_t *)tmp, (const uint8_t *)STR(0x5eb884, "Mege/mini/list_card.txt"), &alloc_storage[1]);

        uint32_t obj2 = (uint32_t)CardArt_MiniList;
        uint32_t vt2 = *(uint32_t *)obj2;
        uint32_t fn2 = *(uint32_t *)vt2;
        CALL_THIS(fn2, obj2, tmp[0], tmp[1], tmp[2], tmp[3]);

        uint32_t r1 = CALL(ImageList_Get, (uint32_t)CardArt_FullList, 0);
        uint32_t rvt1 = *(uint32_t *)r1;
        uint32_t rfn1 = *(uint32_t *)(rvt1 + 0x38);
        CALL_THIS(rfn1, r1, (uint32_t)0x5f2ffc, (uint32_t)0x5f3000);

        uint32_t r2 = CALL(ImageList_Get, (uint32_t)CardArt_MiniList, 0);
        uint32_t rvt2 = *(uint32_t *)r2;
        uint32_t rfn2 = *(uint32_t *)(rvt2 + 0x38);
        CALL_THIS(rfn2, r2, (uint32_t)0x5f3004, (uint32_t)0x5f3008);
    }

    CALL(DeckCardInfo_Construct, self + 0xa0);
    CALL(TrunkPanel_Construct, self + 0x48c);
    CALL(Surface_Construct, self + 0x5254);
    CALL(Surface_Construct, self + 0x52dc);
    CALL(DeckTable_Construct, self + 0x536c);

    FIELD(uint32_t, self, 0x5f6c) = 0;
    FIELD(uint32_t, self, 0x5f68) = ADDR(FileWindowRef_Vtable);
    FIELD(uint32_t, self, 0x5f74) = 0;
    FIELD(uint32_t, self, 0x5f70) = 0;

    CALL(ScreenObject_Construct, self + 0x5f78, 1);
    CALL(Layout_Construct, self + 0x5f88);
    CALL(SharedRef_ConstructInput, self + 0x6014, 0, 0);

    FIELD(uint32_t, self, 0x6028) = 0;
    FIELD(uint32_t, self, 0x6030) = 0;
    FIELD(uint8_t, self, 0x603d) = 0;
    FIELD(uint32_t, self, 0x5f78) = ADDR(Button_Vtable);
    FIELD(uint8_t, self, 0x6038) = 1;
    FIELD(uint8_t, self, 0x6039) = 0;
    FIELD(uint8_t, self, 0x6034) = 0;
    FIELD(uint8_t, self, 0x603a) = 0;
    FIELD(uint8_t, self, 0x6037) = 0;
    FIELD(uint8_t, self, 0x6035) = 0;
    FIELD(uint8_t, self, 0x603b) = 1;
    FIELD(uint8_t, self, 0x603c) = 0;

    CALL(Button_Construct, self + 0x6040);
    CALL(Button_Construct, self + 0x6108);
    CALL(SharedRef_ConstructPanel, self + 0x61d4, 0, 0);
    CALL(Vector_Construct, self + 0x61e4);

    DialogList_Current = (uint32_t)(self + 0x61d4);
    FIELD(uint32_t, self, 0x00) = ADDR(DeckEdit_Vtable);
    return (uint32_t)self;
}
