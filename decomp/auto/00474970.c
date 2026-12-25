#include "../decomp.h"

/* Releases a refcounted buffer, tears down the sub-objects at +0x64 and +0x04, and resets their vtables */
GAME_FN(0x474970, THISCALL, void, WarningScrollBar_Destruct, (uint8_t *self)) {
    uint32_t v = FIELD(uint32_t, self, 0xe4);
    if (v != 0) {
        uint8_t *p = (uint8_t *)(uintptr_t)(v - 1);
        uint8_t c = *p;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, v - 1);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0;
    FIELD(uint32_t, self, 0x64) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x64, 0x7fffffff);
    uint32_t last  = FIELD(uint32_t, self, 0xc8);
    uint32_t first = FIELD(uint32_t, self, 0xc4);
    CALL(OwnVec_Erase, self + 0xc0, first, last);
    CALL(OwnVec_Clear, self + 0xc0);
    CALL(AssetList_Destruct, self + 0x64);
    FIELD(uint32_t, self, 0x0) = ADDR(Control_Vtable);
    FIELD(uint32_t, self, 0x4) = ADDR(MouseRef_Vtable);
    uint32_t eax = FIELD(uint32_t, self, 0xc);
    if (eax != 0) {
        if (eax == (uint32_t)(uintptr_t)(self + 4)) {
            uint32_t ecx = FIELD(uint32_t, self, 8);
            if (ecx != 0) {
                uint32_t vt = *(uint32_t *)(uintptr_t)ecx;
                CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x24), ecx, 1);
            }
        } else {
            uint32_t ecx = FIELD(uint32_t, self, 0x10);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)eax, 0xc) = ecx;
            uint32_t edx = FIELD(uint32_t, self, 0x10);
            uint32_t e2 = FIELD(uint32_t, self, 0xc);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)edx, 8) = e2;
        }
        FIELD(uint32_t, self, 0x10) = 0;
        FIELD(uint32_t, self, 0xc) = 0;
    }
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 4) = ADDR(BaseRef_Vtable);
}
