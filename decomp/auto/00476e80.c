#include "../decomp.h"

static void SlotProcess_476e80(uint8_t *self, uint32_t arg, uint32_t *idx_slot,
                               uint32_t k, uint32_t vtbl_off, uint32_t a2, uint32_t a3)
{
    uint32_t objA = FIELD(uint32_t, self, 0x60);
    *idx_slot = k;
    uint32_t vtA = FIELD(uint32_t, (void *)(uintptr_t)objA, 0);
    uint32_t fnA = FIELD(uint32_t, (void *)(uintptr_t)vtA, 0);
    CALL_THIS(fnA, (void *)(uintptr_t)objA, idx_slot);

    uint32_t idx = *idx_slot;
    uint32_t vtB = FIELD(uint32_t, self, 0x10);
    uint32_t fnB = FIELD(uint32_t, (void *)(uintptr_t)vtB, 0x8);
    CALL_THIS(fnB, (void *)(self + 0x10), idx, 0xffffffffu);

    uint32_t arr = FIELD(uint32_t, self, 0x38);
    uint32_t idx2 = *idx_slot;
    FIELD(uint32_t, (void *)(uintptr_t)arr, idx2 * 4) = 0;

    uint32_t arr70 = FIELD(uint32_t, self, 0x70);
    uint32_t idx3 = *idx_slot;
    uint32_t v = FIELD(uint32_t, (void *)(uintptr_t)arr70, idx3 * 8 + 4);
    uint32_t vtArg = FIELD(uint32_t, (void *)(uintptr_t)arg, 0);
    uint32_t fnArg = FIELD(uint32_t, (void *)(uintptr_t)vtArg, vtbl_off);
    CALL_THIS(fnArg, (void *)(uintptr_t)arg, v, a2, a3, 0u, 0u, 0u);
}

GAME_FN(0x476e80, THISCALL, uint32_t, SideBalance_Draw, (uint8_t *self, uint32_t arg))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *idx_slot = (uint32_t *)(frame + 0x18);

    int32_t v9c = FIELD(int32_t, self, 0x9c);
    uint32_t sel;
    if (v9c > 0) sel = 2;
    else if (v9c < 0) sel = 4;
    else sel = 3;

    uint32_t obj1 = CALL(ImageList_Get, (void *)(self + 0x10), sel);
    uint32_t vt1 = FIELD(uint32_t, (void *)(uintptr_t)obj1, 0);
    uint32_t fn1 = FIELD(uint32_t, (void *)(uintptr_t)vt1, 0x38);
    CALL_THIS(fn1, (void *)(uintptr_t)obj1, (void *)(frame + 0xc), (void *)(frame + 0x10));

    uint32_t vtA8 = FIELD(uint32_t, self, 0xa8);
    uint32_t fnA8 = FIELD(uint32_t, (void *)(uintptr_t)vtA8, 0x64);
    CALL_THIS(fnA8, (void *)(self + 0xa8), 0u, 0u);

    uint32_t vt128 = FIELD(uint32_t, self, 0x128);
    uint32_t fn128 = FIELD(uint32_t, (void *)(uintptr_t)vt128, 0x64);
    CALL_THIS(fn128, (void *)(self + 0x128), 0u, 0u);

    if (FIELD(uint32_t, self, 0xa0) != 0) {
        int32_t t = (int32_t)((uint32_t)FIELD(uint32_t, self, 0xa4) << 7);
        int32_t q = t / 10;
        if (q >= 0x80) q = 0x80;
        int32_t l0 = FIELD(int32_t, frame, 0xc);
        uint32_t idx = ((uint32_t)(q - 0x80)) & 0x1ff;
        int32_t table = *(const int32_t *)(uintptr_t)(ADDR(Math_Cosines) + idx * 4u);
        int32_t prod = (int32_t)((uint32_t)table * (uint32_t)l0);
        int32_t shifted = prod >> 16;
        int32_t y = shifted - l0 + 0x320;
        uint32_t x = (uint32_t)(uintptr_t)(self + 0xa8) + ((uint32_t)FIELD(uint32_t, self, 0x22c) << 7);
        uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)arg, 0);
        uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vt, 0x8);
        CALL_THIS(fn, (void *)(uintptr_t)arg, x, y, 0x127u, 0u, 0u, 0u);
    }

    if (FIELD(uint32_t, self, 0x9c) != 0) {
        int32_t e = (int32_t)FIELD(uint32_t, self, 0xa4) - 0xf;
        int32_t m = (e > 0) ? e : 0;
        int32_t t = (int32_t)((uint32_t)m << 7);
        int32_t q = t / 10;
        if (q >= 0x80) q = 0x80;
        int32_t l0 = FIELD(int32_t, frame, 0xc);
        uint32_t idx = ((uint32_t)(q - 0x80)) & 0x1ff;
        int32_t table = *(const int32_t *)(uintptr_t)(ADDR(Math_Cosines) + idx * 4u);
        int32_t prod = (int32_t)((uint32_t)table * (uint32_t)l0);
        int32_t shifted = prod >> 16;
        int32_t y = 0x320 - shifted;
        uint32_t x = (uint32_t)(uintptr_t)(self + 0xa8) + ((uint32_t)FIELD(uint32_t, self, 0x228) << 7);
        uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)arg, 0);
        uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vt, 0x8);
        CALL_THIS(fn, (void *)(uintptr_t)arg, x, y, 0x127u, 0u, 0u, 0u);
    }

    SlotProcess_476e80(self, arg, idx_slot, 9, 0x4c, 0x2ea, 0x139);
    SlotProcess_476e80(self, arg, idx_slot, 0xa, 0x4c, 0x2b0, 0x13e);
    SlotProcess_476e80(self, arg, idx_slot, 0xb, 0x4c, 0x2b0, 0x1e0);
    SlotProcess_476e80(self, arg, idx_slot, 8, 0x8, 0x2e7, 0x13e);

    if (FIELD(uint32_t, self, 0x9c) != 0) {
        FIELD(uint32_t, self, 0x2d0) = 0x2f5;
        FIELD(uint32_t, self, 0x2d4) = 0x153;
        uint32_t vt = FIELD(uint32_t, self, 0x230);
        uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vt, 0xc);
        CALL_THIS(fn, (void *)(self + 0x230), arg);
    }

    uint32_t r = FIELD(uint32_t, self, 0xa4);
    if (r != 0x100) {
        r++;
        FIELD(uint32_t, self, 0xa4) = r;
    }
    return r;
}
