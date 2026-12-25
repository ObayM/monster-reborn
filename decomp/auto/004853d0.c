#include "../decomp.h"

/* destructor: tears down all sub-objects in the multi-base class, releases referenced globals, sets final vtable */
GAME_FN(0x4853d0, THISCALL, void, TrunkScreen_Destruct, (uint8_t *self)) {
    uint32_t eax;
    uint32_t obj, vtbl;
    uint8_t *edi, *ebp;

    FIELD(uint32_t, self, 0x444) = ADDR(IntArray_Vtable);
    eax = FIELD(uint32_t, self, 0x448);
    if (eax != 0 && FIELD(uint8_t, self, 0x44c) != 0) {
        CALL(Mem_Free, eax);
        FIELD(uint8_t, self, 0x44c) = 0;
    }
    FIELD(uint32_t, self, 0x448) = 0;

    edi = self + 0x37c;
    CALL(String_Tidy, edi + 0x7c, 1);
    FIELD(uint32_t, edi, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), edi, 0x7fffffff);
    ebp = edi + 0x5c;
    CALL(OwnVec_DeleteAll, ebp);
    CALL(OwnVec_Clear, ebp);
    CALL(AssetList_Destruct, edi);
    FIELD(uint32_t, self, 0x370) = ADDR(NumberFont_Vtable);

    eax = NumberFont_Users - 1;
    NumberFont_Users = eax;
    if (eax == 0) {
        obj = (uint32_t)NumberFont_Pictures;
        if (obj != 0) {
            vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vtbl + 0x34), (void *)obj, 1);
            NumberFont_Pictures = (Layout *)(0);
        }
    }

    edi = self + 0x14;
    ebp = edi + 0x26c;
    CALL(Layout_Destruct, ebp + 0x64);
    FIELD(uint32_t, ebp, 0) = ADDR(Control_Vtable);
    CALL(SharedRef_DestructMouse, ebp + 0x4);
    ebp = edi + 0x1e0;
    CALL(String_Tidy, ebp + 0x7c, 1);
    CALL(ImageList_Destruct, ebp);
    CALL(CardInfo_Destruct, edi);
    FIELD(uint32_t, self, 0x10) = ADDR(CardArt_Vtable);

    eax = CardArt_Users - 1;
    CardArt_Users = eax;
    if (eax == 0) {
        obj = (uint32_t)CardArt_FullList;
        if (obj != 0) {
            vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vtbl + 0x34), (void *)obj, 1);
            CardArt_FullList = (Layout *)(0);
        }
        obj = (uint32_t)CardArt_MiniList;
        if (obj != 0) {
            vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vtbl + 0x34), (void *)obj, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }

    FIELD(uint32_t, self, 0) = ADDR(Screen_BaseVtable);
}
