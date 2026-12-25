#include "../decomp.h"

/* destructor: resets a vtable slot, frees a buffer, and releases a ref-counted string/pointer */
GAME_FN(0x543f00, THISCALL, void, Archive_Destruct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x14) = ADDR(OwnedArray_ArchiveEntryVtable);
    {
        uint32_t p = FIELD(uint32_t, self, 0x18);
        if (p != 0 && self[0x1c] != 0) {
            CALL(Mem_Free, p);
            self[0x1c] = 0;
        }
    }
    FIELD(uint32_t, self, 0x18) = 0;
    {
        uint32_t q = FIELD(uint32_t, self, 0x4);
        if (q != 0) {
            uint8_t *ref = (uint8_t *)(q - 1);
            uint8_t c = *ref;
            if (c != 0 && c != 0xff) {
                *ref = (uint8_t)(c - 1);
                FIELD(uint32_t, self, 0x4) = 0;
                FIELD(uint32_t, self, 0x8) = 0;
                FIELD(uint32_t, self, 0xc) = 0;
                return;
            }
            CALL(Mem_Free, ref);
        }
    }
    FIELD(uint32_t, self, 0x4) = 0;
    FIELD(uint32_t, self, 0x8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
}
