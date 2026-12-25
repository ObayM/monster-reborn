#include "../decomp.h"

/* Destructor-style cleanup: release a ref-counted string, reset subobjects, and release a shared reference */
GAME_FN(0x46c940, THISCALL, void, TrunkBar_Destruct, (uint8_t *self)) {
    uint32_t ref = FIELD(uint32_t, self, 0xe4);
    if (ref != 0) {
        uint8_t *count = (uint8_t *)(ref - 1);
        uint8_t users = *count;
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)count);
        } else {
            *count = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0;

    FIELD(uint32_t, self, 0x64) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x64, 0x7fffffff);

    uint32_t first = FIELD(uint32_t, self, 0xc4);
    uint32_t last = FIELD(uint32_t, self, 0xc8);
    CALL(OwnVec_Erase, self + 0xc0, first, last);
    CALL(OwnVec_Clear, self + 0xc0);
    CALL(AssetList_Destruct, self + 0x64);

    FIELD(uint32_t, self, 0x0) = ADDR(Control_Vtable);
    FIELD(uint32_t, self, 0x4) = ADDR(MouseRef_Vtable);
    uint32_t link = FIELD(uint32_t, self, 0xc);
    if (link != 0) {
        if (link == (uint32_t)(self + 4)) {
            uint32_t obj = FIELD(uint32_t, self, 0x8);
            if (obj != 0) {
                uint32_t vtbl = FIELD(uint32_t, obj, 0);
                CALL_THIS(FIELD(uint32_t, vtbl, 0x24), obj, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, self, 0x10);
            FIELD(uint32_t, link, 0xc) = prev;
            prev = FIELD(uint32_t, self, 0x10);
            uint32_t next = FIELD(uint32_t, self, 0xc);
            FIELD(uint32_t, prev, 0x8) = next;
        }
        FIELD(uint32_t, self, 0x10) = 0;
        FIELD(uint32_t, self, 0xc) = 0;
    }
    FIELD(uint32_t, self, 0x8) = 0;
    FIELD(uint32_t, self, 0x4) = ADDR(BaseRef_Vtable);
}
