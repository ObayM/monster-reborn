#include "../decomp.h"

/* initializes several subobjects and their vtables, then releases two globals on the last counter decrement */
GAME_FN(0x485580, THISCALL, void, DeckEdit_Destruct, (uint8_t *self)) {
    uint8_t *p = self;

    CALL(Vector_DestroyAll, p + 0x61e4);
    FIELD(uint32_t, p, 0x61d4) = ADDR(PanelRef_Vtable);
    CALL(SharedRef_Release, p + 0x61d4);
    FIELD(uint32_t, p, 0x61d4) = ADDR(BaseRef_Vtable);

    FIELD(uint32_t, p, 0x61a4) = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, p + 0x61a4);
    FIELD(uint32_t, p, 0x61a4) = ADDR(BaseRef_Vtable);
    CALL(Layout_Destruct, p + 0x6118);
    CALL(ScreenObject_Destruct, p + 0x6108);

    FIELD(uint32_t, p, 0x60dc) = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, p + 0x60dc);
    FIELD(uint32_t, p, 0x60dc) = ADDR(BaseRef_Vtable);
    CALL(Layout_Destruct, p + 0x6050);
    CALL(ScreenObject_Destruct, p + 0x6040);

    FIELD(uint32_t, p, 0x6014) = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, p + 0x6014);
    FIELD(uint32_t, p, 0x6014) = ADDR(BaseRef_Vtable);
    CALL(Layout_Destruct, p + 0x5f88);
    CALL(ScreenObject_Destruct, p + 0x5f78);

    FIELD(uint32_t, p, 0x5f68) = ADDR(FileWindowRef_Vtable);
    CALL(SharedRef_Release, p + 0x5f68);
    FIELD(uint32_t, p, 0x5f68) = ADDR(BaseRef_Vtable);

    FIELD(uint32_t, p, 0x536c) = ADDR(DeckTable_Vtable);
    CALL(Vector_DestroyAll, p + 0x5f4c);
    CALL(DashRect_Destruct, p + 0x5de8);
    CALL(Vector_DestroyAll, p + 0x5dd4);
    CALL(SharedRef_DestructSideBalance, p + 0x5dc4);
    CALL(SharedRef_DestructPanel, p + 0x5db4);

    CALL(Array_DestructEach, p + 0x5cd0, 0x18, 9, AT_Vector_FreeEntries);
    CALL(Array_DestructEach, p + 0x5c60, 0x1c, 4, AT_NamedEntry_Destruct);
    CALL(Array_DestructEach, p + 0x5578, 0xd8, 8, AT_Label_Destruct);

    CALL(Layout_Destruct, p + 0x5480);

    CALL(Array_DestructEach, p + 0x541c, 0x10, 4, AT_Vector_DestroyAll);
    CALL(Array_DestructEach, p + 0x53dc, 0x10, 4, AT_Vector_DestroyAll);

    CALL(SharedRef_DestructTile, p + 0x53cc);
    CALL(Array_DestructEach, p + 0x538c, 0x10, 4, AT_Vector_DestroyAll);

    CALL(Surface_Destruct, p + 0x52dc);
    CALL(Surface_Destruct, p + 0x5254);
    CALL(TrunkPanel_Destruct, p + 0x48c);
    CALL(DetailBar_Destruct, p + 0x39c);
    CALL(Surface_Destruct, p + 0x31c);
    CALL(Layout_Destruct, p + 0x290);
    CALL(CardInfo_Destruct, p + 0xa0);

    FIELD(uint32_t, p, 0x9c) = ADDR(CardArt_Vtable);

    {
        uint32_t count = CardArt_Users - 1;
        CardArt_Users = count;
        if (count == 0) {
            void *obj = (void *)(uint32_t)CardArt_FullList;
            if (obj != 0) {
                uint32_t *vt = (uint32_t *)*(uint32_t *)obj;
                CALL_THIS(vt[13], obj, 1);
                CardArt_FullList = (Layout *)(0);
            }
            obj = (void *)(uint32_t)CardArt_MiniList;
            if (obj != 0) {
                uint32_t *vt = (uint32_t *)*(uint32_t *)obj;
                CALL_THIS(vt[13], obj, 1);
                CardArt_MiniList = (Layout *)(0);
            }
        }
    }

    CALL(Layout_Destruct, p + 0x10);
    FIELD(uint32_t, p, 0) = ADDR(Screen_BaseVtable);
}
