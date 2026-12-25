#include "../types/image_list.h"

/* lets go of every subobject, and drops the shared card art when this was its last user */
GAME_FN(0x485580, THISCALL, void, DeckEdit_Destruct, (uint8_t *self)) {
    CALL(Vector_DestroyAll, self + 0x61e4);
    FIELD(uint32_t, self, 0x61d4) = ADDR(PanelRef_Vtable);
    CALL(SharedRef_Release, self + 0x61d4);
    FIELD(uint32_t, self, 0x61d4) = ADDR(BaseRef_Vtable);

    FIELD(uint32_t, self, 0x61a4) = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, self + 0x61a4);
    FIELD(uint32_t, self, 0x61a4) = ADDR(BaseRef_Vtable);
    CALL(Layout_Destruct, self + 0x6118);
    CALL(ScreenObject_Destruct, self + 0x6108);

    FIELD(uint32_t, self, 0x60dc) = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, self + 0x60dc);
    FIELD(uint32_t, self, 0x60dc) = ADDR(BaseRef_Vtable);
    CALL(Layout_Destruct, self + 0x6050);
    CALL(ScreenObject_Destruct, self + 0x6040);

    FIELD(uint32_t, self, 0x6014) = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, self + 0x6014);
    FIELD(uint32_t, self, 0x6014) = ADDR(BaseRef_Vtable);
    CALL(Layout_Destruct, self + 0x5f88);
    CALL(ScreenObject_Destruct, self + 0x5f78);

    FIELD(uint32_t, self, 0x5f68) = ADDR(FileWindowRef_Vtable);
    CALL(SharedRef_Release, self + 0x5f68);
    FIELD(uint32_t, self, 0x5f68) = ADDR(BaseRef_Vtable);

    FIELD(uint32_t, self, 0x536c) = ADDR(DeckTable_Vtable);
    CALL(Vector_DestroyAll, self + 0x5f4c);
    CALL(DashRect_Destruct, self + 0x5de8);
    CALL(Vector_DestroyAll, self + 0x5dd4);
    CALL(SharedRef_DestructSideBalance, self + 0x5dc4);
    CALL(SharedRef_DestructPanel, self + 0x5db4);

    CALL(Array_DestructEach, self + 0x5cd0, 0x18, 9, AT_Vector_FreeEntries);
    CALL(Array_DestructEach, self + 0x5c60, 0x1c, 4, AT_NamedEntry_Destruct);
    CALL(Array_DestructEach, self + 0x5578, 0xd8, 8, AT_Label_Destruct);

    CALL(Layout_Destruct, self + 0x5480);

    CALL(Array_DestructEach, self + 0x541c, 0x10, 4, AT_Vector_DestroyAll);
    CALL(Array_DestructEach, self + 0x53dc, 0x10, 4, AT_Vector_DestroyAll);

    CALL(SharedRef_DestructTile, self + 0x53cc);
    CALL(Array_DestructEach, self + 0x538c, 0x10, 4, AT_Vector_DestroyAll);

    CALL(Surface_Destruct, self + 0x52dc);
    CALL(Surface_Destruct, self + 0x5254);
    CALL(TrunkPanel_Destruct, self + 0x48c);
    CALL(DetailBar_Destruct, self + 0x39c);
    CALL(Surface_Destruct, self + 0x31c);
    CALL(Layout_Destruct, self + 0x290);
    CALL(CardInfo_Destruct, self + 0xa0);

    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

    if (--CardArt_Users == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    CALL(Layout_Destruct, self + 0x10);
    FIELD(uint32_t, self, 0) = ADDR(Screen_BaseVtable);
}
