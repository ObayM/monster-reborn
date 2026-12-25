#include "../decomp.h"

/* Constructs the main card/list game object and initializes its subobjects and shared game resources. */
GAME_FN(0x484330, THISCALL, uint32_t *, SideDeckScreen_Construct, (uint8_t *self)) {
    uint8_t slotD, slotE, slotF;
    union { uint32_t w[4]; uint8_t b[16]; } tmp;
    uint8_t *edi;
    uint8_t *obj1;
    uint8_t *obj2;
    uint8_t *o1;
    uint8_t *o2;
    uint8_t *p1;
    uint8_t *p2;
    uint32_t *vt;
    uint32_t old;
    uint32_t res;

    slotD = ORIG_STACK(uint8_t, 0x0d);
    slotE = ORIG_STACK(uint8_t, 0x0e);
    slotF = ORIG_STACK(uint8_t, 0x0f);

    FIELD(uint8_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(Screen_Vtable);

    edi = self + 0x10;
    CALL(ImageList_ConstructBase, edi);
    CALL(Vector_Construct, edi + 0x5c);

    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;
    FIELD(uint8_t, edi, 0x7c) = slotD;

    CALL(String_Tidy, edi + 0x7c, 0);

    FIELD(uint32_t, edi, 0x00) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

    old = CardArt_Users;
    CardArt_Users = old + 1;

    if (old == 0) {
        obj1 = (uint8_t *)(uint32_t)CALL(Mem_Alloc, 0x8c);
        if (obj1 != 0) {
            CALL(ImageList_Construct, obj1);
            CALL(Vector_ConstructWithAlloc, obj1 + 0x7c, &slotD);
            FIELD(uint32_t, obj1, 0x00) = ADDR(Layout_Vtable);
        }

        CardArt_FullList = (Layout *)((uint32_t)obj1);

        obj2 = (uint8_t *)(uint32_t)CALL(Mem_Alloc, 0x8c);
        if (obj2 != 0) {
            res = CALL(Layout_Construct, obj2);
        } else {
            res = 0;
        }
        CardArt_MiniList = (Layout *)(res);

        CALL(String_Construct, tmp.b, STR(0x5eb89c, "Mege/card/list_card.txt"), &slotE);
        o1 = (uint8_t *)(uint32_t)CardArt_FullList;
        vt = *(uint32_t **)o1;
        CALL_THIS(vt[0], o1, tmp.w[0], tmp.w[1], tmp.w[2], tmp.w[3]);

        CALL(String_Construct, tmp.b, STR(0x5eb884, "Mege/mini/list_card.txt"), &slotF);
        o2 = (uint8_t *)(uint32_t)CardArt_MiniList;
        vt = *(uint32_t **)o2;
        CALL_THIS(vt[0], o2, tmp.w[0], tmp.w[1], tmp.w[2], tmp.w[3]);

        o1 = (uint8_t *)(uint32_t)CardArt_FullList;
        p1 = (uint8_t *)(uint32_t)CALL(ImageList_Get, o1, 0);
        vt = *(uint32_t **)p1;
        CALL_THIS(vt[0x38 / 4], p1, 0x5f2ffc, 0x5f3000);

        o2 = (uint8_t *)(uint32_t)CardArt_MiniList;
        p2 = (uint8_t *)(uint32_t)CALL(ImageList_Get, o2, 0);
        vt = *(uint32_t **)p2;
        CALL_THIS(vt[0x38 / 4], p2, 0x5f3004, 0x5f3008);
    }

    CALL(DeckCardInfo_Construct, self + 0xa0);
    CALL(Surface_Construct, self + 0x48c);
    CALL(DeckTable_Construct, self + 0x518);

    FIELD(uint32_t, self, 0x1118) = 0;
    FIELD(uint32_t, self, 0x1114) = ADDR(FileWindowRef_Vtable);
    FIELD(uint32_t, self, 0x1120) = 0;
    FIELD(uint32_t, self, 0x111c) = 0;

    edi = self + 0x1124;
    CALL(SharedRef_ConstructPanel, edi, 0, 0);
    CALL(Vector_ConstructWithAlloc, edi + 0x10, &slotF);

    DialogList_Current = (uint32_t)edi;

    CALL(Button_Construct, self + 0x1148);

    FIELD(uint32_t, self, 0x00) = ADDR(SideDeckScreen_Vtable);
    return (uint32_t *)self;
}
