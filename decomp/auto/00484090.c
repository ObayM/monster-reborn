#include "../decomp.h"

static void destroy_array_484090(uint8_t *p) {
    uint32_t first = FIELD(uint32_t, p, 0x4);
    uint32_t last = FIELD(uint32_t, p, 0x8);
    CALL_THIS(AT_Array_DestroyRange, p, first, last);
    uint32_t begin = FIELD(uint32_t, p, 0x4);
    CALL(sub_54a2d0, begin);
    FIELD(uint32_t, p, 0x4) = 0;
    FIELD(uint32_t, p, 0x8) = 0;
    FIELD(uint32_t, p, 0xc) = 0;
}

static void release_shared_inline_484090(uint8_t *p) {
    uint32_t next = FIELD(uint32_t, p, 0x8);
    if (next != 0) {
        if (next == (uint32_t)(uintptr_t)p) {
            uint32_t obj = FIELD(uint32_t, p, 0x4);
            if (obj != 0) {
                uint8_t *objp = (uint8_t *)(uintptr_t)obj;
                uint32_t vtbl = FIELD(uint32_t, objp, 0x0);
                uint32_t fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vtbl, 0x0);
                CALL_THIS(fn, objp, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, p, 0xc);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)next, 0xc) = prev;
            /* both are read again, the store above may have moved them */
            uint32_t prev2 = *(volatile uint32_t *)(p + 0xc);
            uint32_t next2 = *(volatile uint32_t *)(p + 0x8);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)prev2, 0x8) = next2;
        }
        FIELD(uint32_t, p, 0xc) = 0;
        FIELD(uint32_t, p, 0x8) = 0;
    }
}

/* destructor-like cleanup for the large game object */
GAME_FN(0x484090, THISCALL, uint32_t, sub_484090, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x0) = 0x5db7ec;

    destroy_array_484090(self + 0xbe0);

    uint8_t *edi = self + 0xa7c;
    CALL(sub_4a9db0, edi + 0xa0);
    uint8_t *ebp = edi + 0x14;
    CALL(RefString_Release, ebp + 0x7c, 1);
    CALL(sub_40eb30, ebp);
    CALL(sub_45cfe0, edi);

    destroy_array_484090(self + 0xa68);

    uint8_t *p = self + 0xa58;
    FIELD(uint32_t, p, 0x0) = 0x5db7f0;
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0x0) = 0x5da448;

    p = self + 0xa48;
    FIELD(uint32_t, p, 0x0) = 0x5db058;
    release_shared_inline_484090(p);
    FIELD(uint32_t, p, 0x4) = 0;
    FIELD(uint32_t, p, 0x0) = 0x5da448;

    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(uintptr_t)(self + 0x964), 0x18, 9, AT_Vector_FreeEntries);
    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(uintptr_t)(self + 0x8f4), 0x1c, 4, AT_Holder_ReleaseData);
    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(uintptr_t)(self + 0x20c), 0xd8, 8, AT_Obj_Destroy_463a40);

    uint8_t *edi114 = self + 0x114;
    CALL(RefString_Release, edi114 + 0x7c, 1);
    FIELD(uint32_t, edi114, 0x0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), edi114, 0x7fffffff);

    uint8_t *ebp114 = edi114 + 0x5c;
    CALL(Vec_ClearOwned, ebp114);
    CALL(OwnVec_Clear, ebp114);
    CALL(sub_549630, edi114);

    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(uintptr_t)(self + 0xb0), 0x10, 4, AT_Vector_DestroyAll);
    CALL(VectorDtorIterator_5c3c2d, (uint32_t)(uintptr_t)(self + 0x70), 0x10, 4, AT_Vector_DestroyAll);

    p = self + 0x60;
    FIELD(uint32_t, p, 0x0) = STR(0x5db7f8, "p}G");
    release_shared_inline_484090(p);
    FIELD(uint32_t, p, 0x4) = 0;
    FIELD(uint32_t, p, 0x0) = 0x5da448;

    return CALL(VectorDtorIterator_5c3c2d, (uint32_t)(uintptr_t)(self + 0x20), 0x10, 4, AT_Vector_DestroyAll);
}
