#include "../decomp.h"

/* destructor: resets vtables and releases the owned buffers and shared ref in reverse order */
static uint32_t Load32Volatile(const void *p) {
    return *(const volatile uint32_t *)p;
}
static void Store32Volatile(void *p, uint32_t v) {
    *(volatile uint32_t *)p = v;
}

GAME_FN(0x549630, THISCALL, void, AssetList_Destruct, (uint8_t *self)) {
    uint8_t *ref = self + 0x4c;
    uint32_t next_old;

    FIELD(uint32_t, self, 0x0) = ADDR(AssetList_Vtable);
    CALL(AssetList_FreeArrays, self);

    FIELD(uint32_t, ref, 0x0) = ADDR(SharedRef_ImageVtable);
    next_old = FIELD(uint32_t, ref, 0x8);
    if (next_old != 0) {
        if (next_old == (uint32_t)ref) {
            uint32_t obj = FIELD(uint32_t, ref, 0x4);
            if (obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj, 1);
            }
        } else {
            uint32_t prev_old = FIELD(uint32_t, ref, 0xc);
            uint32_t prev_new, next_new;
            Store32Volatile((uint8_t *)next_old + 0xc, prev_old);
            prev_new = Load32Volatile(ref + 0xc);
            next_new = Load32Volatile(ref + 0x8);
            Store32Volatile((uint8_t *)prev_new + 0x8, next_new);
        }
        FIELD(uint32_t, ref, 0xc) = 0;
        FIELD(uint32_t, ref, 0x8) = 0;
    }
    FIELD(uint32_t, ref, 0x4) = 0;
    FIELD(uint32_t, ref, 0x0) = ADDR(SharedRef_BaseVtable);

    {
        uint32_t p = FIELD(uint32_t, self, 0x40);
        FIELD(uint32_t, self, 0x3c) = ADDR(NameArray_Vtable);
        if (p != 0 && FIELD(uint8_t, self, 0x44) != 0) {
            CALL(String_DeleteArray, p, 3);
            FIELD(uint8_t, self, 0x44) = 0;
        }
        FIELD(uint32_t, self, 0x40) = 0;
    }
    {
        uint32_t p = FIELD(uint32_t, self, 0x34);
        FIELD(uint32_t, self, 0x30) = ADDR(EntryArray_Vtable);
        if (p != 0 && FIELD(uint8_t, self, 0x38) != 0) {
            CALL(Mem_Free, p);
            FIELD(uint8_t, self, 0x38) = 0;
        }
        FIELD(uint32_t, self, 0x34) = 0;
    }
    {
        uint32_t p = FIELD(uint32_t, self, 0x28);
        FIELD(uint32_t, self, 0x24) = ADDR(IntArray_Vtable);
        if (p != 0 && FIELD(uint8_t, self, 0x2c) != 0) {
            CALL(Mem_Free, p);
            FIELD(uint8_t, self, 0x2c) = 0;
        }
        FIELD(uint32_t, self, 0x28) = 0;
    }
    {
        uint32_t p = FIELD(uint32_t, self, 0x1c);
        FIELD(uint32_t, self, 0x18) = ADDR(IntArray_Vtable);
        if (p != 0 && FIELD(uint8_t, self, 0x20) != 0) {
            CALL(Mem_Free, p);
            FIELD(uint8_t, self, 0x20) = 0;
        }
        FIELD(uint32_t, self, 0x1c) = 0;
    }
    {
        uint32_t p = FIELD(uint32_t, self, 0x10);
        FIELD(uint32_t, self, 0xc) = ADDR(OwnedArray_MusicVtable);
        if (p != 0 && FIELD(uint8_t, self, 0x14) != 0) {
            CALL(Mem_Free, p);
            FIELD(uint8_t, self, 0x14) = 0;
        }
        FIELD(uint32_t, self, 0x10) = 0;
    }
}
