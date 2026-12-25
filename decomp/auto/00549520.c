#include "../decomp.h"

/* initializes an object's embedded members and allocates its fourth embedded helper */
GAME_FN(0x549520, THISCALL, uint32_t *, AssetList_Construct, (uint32_t *self)) {
    uint32_t alloc;

    FIELD(uint32_t, self, 0x0c) = ADDR(OwnedArray_MusicVtable);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t,  self, 0x14) = 0;

    FIELD(uint32_t, self, 0x18) = ADDR(IntArray_Vtable);
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint8_t,  self, 0x20) = 0;

    FIELD(uint32_t, self, 0x24) = ADDR(IntArray_Vtable);
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint8_t,  self, 0x2c) = 0;

    FIELD(uint32_t, self, 0x30) = ADDR(EntryArray_Vtable);
    FIELD(uint32_t, self, 0x34) = 0;
    FIELD(uint8_t,  self, 0x38) = 0;

    FIELD(uint32_t, self, 0x3c) = ADDR(NameArray_Vtable);
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint8_t,  self, 0x44) = 0;

    FIELD(uint32_t, self, 0x4c) = ADDR(SharedRef_ImageVtable);
    FIELD(uint32_t, self, 0x50) = 0;
    FIELD(uint32_t, self, 0x54) = 0;
    FIELD(uint32_t, self, 0x58) = 0;

    FIELD(uint32_t, self, 0x00) = ADDR(AssetList_Vtable);
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint8_t,  self, 0x48) = 1;

    alloc = CALL(Mem_Alloc, 4);
    if (alloc != 0) {
        FIELD(uint32_t, (void *)alloc, 0) = ADDR(AssetListTag_Vtable);
    }

    {
        uint32_t vtable = FIELD(uint32_t, self, 0x4c);
        uint32_t method = FIELD(uint32_t, (void *)vtable, 4);
        CALL_THIS(method, (uint8_t *)self + 0x4c);
    }

    if (alloc != 0) {
        FIELD(uint32_t, self, 0x50) = alloc;
        FIELD(uint32_t, self, 0x58) = (uint32_t)(self + 0x13);
        FIELD(uint32_t, self, 0x54) = (uint32_t)(self + 0x13);
    }

    return self;
}
