#include "../decomp.h"

/* initializes a large game object, constructing its member subobjects and setting their vtables in order */
GAME_FN(0x485a70, THISCALL, void, SideDeckScreen_Destruct, (uint8_t *self)) {
    uint32_t v;
    uint32_t obj;
    uint32_t vt;

    FIELD(uint32_t, self, 0x11e4) = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, self + 0x11e4);
    FIELD(uint32_t, self, 0x11e4) = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, self + 0x11d4, 1);
    CALL(ImageList_Destruct, self + 0x1158);
    CALL(ScreenObject_Destruct, self + 0x1148);

    CALL(Vector_DestroyAll, self + 0x1134);
    FIELD(uint32_t, self, 0x1124) = ADDR(PanelRef_Vtable);
    CALL(SharedRef_Release, self + 0x1124);
    FIELD(uint32_t, self, 0x1124) = ADDR(BaseRef_Vtable);

    FIELD(uint32_t, self, 0x1114) = ADDR(FileWindowRef_Vtable);
    CALL(SharedRef_Release, self + 0x1114);
    FIELD(uint32_t, self, 0x1114) = ADDR(BaseRef_Vtable);

    FIELD(uint32_t, self, 0x518) = ADDR(DeckTable_Vtable);
    CALL(Vector_DestroyAll, self + 0x10f8);
    CALL(DashRect_Destruct, self + 0xf94);
    CALL(Vector_DestroyAll, self + 0xf80);

    FIELD(uint32_t, self, 0xf70) = ADDR(SideBalanceRef_Vtable);
    CALL(SharedRef_Release, self + 0xf70);
    FIELD(uint32_t, self, 0xf70) = ADDR(BaseRef_Vtable);
    CALL(SharedRef_DestructPanel, self + 0xf60);

    CALL(Array_DestructEach, (uint32_t)(self + 0xe7c), 0x18, 9, AT_Vector_FreeEntries);
    CALL(Array_DestructEach, (uint32_t)(self + 0xe0c), 0x1c, 4, AT_NamedEntry_Destruct);
    CALL(Array_DestructEach, (uint32_t)(self + 0x724), 0xd8, 8, AT_Label_Destruct);

    CALL(Layout_Destruct, self + 0x62c);
    CALL(Array_DestructEach, (uint32_t)(self + 0x5c8), 0x10, 4, AT_Vector_DestroyAll);
    CALL(Array_DestructEach, (uint32_t)(self + 0x588), 0x10, 4, AT_Vector_DestroyAll);
    CALL(SharedRef_DestructTile, self + 0x578);
    CALL(Array_DestructEach, (uint32_t)(self + 0x538), 0x10, 4, AT_Vector_DestroyAll);

    CALL(Surface_Destruct, self + 0x48c);

    CALL(Layout_Destruct, self + 0x400);
    CALL(Control_Destruct, self + 0x39c);
    CALL(Surface_Destruct, self + 0x31c);
    CALL(Layout_Destruct, self + 0x290);
    CALL(CardInfo_Destruct, self + 0xa0);

    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

    v = CardArt_Users - 1;
    CardArt_Users = v;
    if (v == 0) {
        obj = (uint32_t)CardArt_FullList;
        if (obj != 0) {
            vt = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vt + 0x34), (void *)obj, 1);
            CardArt_FullList = (Layout *)(0);
        }
        obj = (uint32_t)CardArt_MiniList;
        if (obj != 0) {
            vt = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vt + 0x34), (void *)obj, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }

    CALL(String_Tidy, self + 0x8c, 1);
    CALL(ImageList_Destruct, self + 0x10);
    FIELD(uint32_t, self, 0x0) = ADDR(Screen_BaseVtable);
}
