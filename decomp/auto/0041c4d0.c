#include "../decomp.h"

/* destructor that resets vtables and releases owned subobjects */
GAME_FN(0x41c4d0, THISCALL, uint32_t, DuelDetail_Destruct, (uint32_t *self)) {
    uint32_t *edi;
    uint32_t eax;
    uint32_t ecx;

    self[0x9b] = ADDR(Control_Vtable);
    edi = self + 0x9c;
    *edi = ADDR(SharedRef_MouseVtable);
    eax = edi[2];
    if (eax != 0) {
        if ((uint32_t *)eax == edi) {
            ecx = edi[1];
            if (ecx != 0) {
                uint32_t *obj = (uint32_t *)ecx;
                CALL_THIS(((uint32_t *)*obj)[9], obj, 1);
            }
        } else {
            uint32_t *p = (uint32_t *)eax;
            uint32_t v = edi[3];
            p[3] = v;
            v = edi[3];
            eax = edi[2];
            ((uint32_t *)v)[2] = eax;
        }
        edi[3] = 0;
        edi[2] = 0;
    }
    edi[1] = 0;
    *edi = ADDR(SharedRef_BaseVtable);

    eax = self[0x98];
    edi = self + 0x78;
    if (eax != 0) {
        uint8_t *rc = (uint8_t *)(eax - 1);
        uint8_t c = *rc;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, rc);
        } else {
            *rc = (uint8_t)(c - 1);
        }
    }
    self[0x98] = 0;
    self[0x99] = 0;
    self[0x9a] = 0;
    *edi = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), edi, 0x7fffffffu);
    CALL(OwnVec_DeleteAll, self + 0x8f);
    CALL(OwnVec_Clear, self + 0x8f);
    CALL(AssetList_Destruct, edi);

    self[0] = ADDR(CardInfo_Vtable);
    edi = self + 0x37;
    *edi = 0x5da90cu;
    CALL(Font_Destruct, self + 0x57);
    CALL(Surface_Destruct, edi);

    edi = self + 0x32;
    CALL(SharedRef_DestructTextLayout, self + 0x33);
    *edi = ADDR(TextLayoutRef_BaseVtable);

    edi = self + 0x2e;
    *edi = 0x5da904u;
    CALL(SharedRef_Release, edi);
    *edi = ADDR(SharedRef_BaseVtable);
    CALL(String_Tidy, self + 0x2a, 1);

    edi = self + 0x7;
    CALL(String_Tidy, self + 0x26, 1);
    CALL(ImageList_Destruct, edi);
    CALL(CardArt_DestructBase, self + 0x6);

    return CALL(ScreenObject_Destruct, self);
}
