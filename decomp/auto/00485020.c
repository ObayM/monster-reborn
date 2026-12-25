#include "../decomp.h"

/* destructor: drops three shared refs, tears down sub-objects, then resets the base vtable */
static void SharedRef_Drop_485020(uint32_t *p, uint32_t vt) {
    uint32_t n;
    p[0] = vt;
    n = p[2];
    if (n != 0) {
        if (n == (uint32_t)p) {
            uint32_t obj = p[1];
            if (obj != 0) {
                CALL_THIS(*(uint32_t *)*(uint32_t *)obj, obj, 1);
            }
        } else {
            ((uint32_t *)n)[3] = p[3];
            ((uint32_t *)p[3])[2] = p[2];
        }
        p[3] = 0;
        p[2] = 0;
    }
    p[1] = 0;
    p[0] = ADDR(BaseRef_Vtable);
}

GAME_FN(0x485020, THISCALL, void, ResultScreen_Destruct, (uint32_t *self)) {
    uint32_t *esi;
    uint32_t *edi;
    uint32_t *local;

    SharedRef_Drop_485020(self + 0x3c, ADDR(FileWindowRef_Vtable));
    SharedRef_Drop_485020(self + 0x38, ADDR(MessageBoxRef_Vtable));
    SharedRef_Drop_485020(self + 0x34, 0x5db048);

    edi = self + 0xb;
    esi = edi + 6;
    CALL(String_Tidy, (uint32_t)(esi + 0x1f), 1);
    esi[0] = ADDR(ImageList_Vtable);
    CALL(ImageList_FreeAll, (uint32_t)esi);
    CALL(OwnVec_Clear, (uint32_t)(esi + 0x17));
    CALL(AssetList_Destruct, (uint32_t)esi);
    CALL(ScreenObject_Destruct, (uint32_t)edi);

    esi = self + 6;
    esi[0] = ADDR(ObjectList_Vtable);
    {
        uint32_t *tmp = esi;
        local = tmp;
        CALL(DwordMap_EraseKey, 0x5f3328, (uint32_t)&local);
    }
    if (esi != 0) {
        esi = esi + 1;
    } else {
        esi = 0;
    }
    CALL_THIS(AT_Vector_DestroyRefs, (uint32_t)esi, esi[1], esi[2]);
    CALL(Mem_Free, esi[1]);
    esi[1] = 0;
    esi[2] = 0;
    esi[3] = 0;
    self[0] = ADDR(Screen_BaseVtable);
}
