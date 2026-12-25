#include "../decomp.h"

/* UI helper: computes a position from a selector (2/3, 8, 4) and calls PointerGlide_StartIfKeysUsed */
GAME_FN(0x488d10, THISCALL, uint32_t, TitleScreen_MoveCursorToItem,
        (uint8_t *self, int32_t p2_arg, int32_t p3_arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *local_slot = (int32_t *)(frame + 0x08);
    int32_t *p2_slot = (int32_t *)(frame + 0x10);
    int32_t *p3_slot = (int32_t *)(frame + 0x14);
    uint32_t global = Pointer_Object;
    int32_t p2;

    *local_slot = (int32_t)(uintptr_t)self;
    *p2_slot = p2_arg;
    *p3_slot = p3_arg;

    p2 = *p2_slot;

    if (p2 == 2 || p2 == 3) {
        uint8_t *tbl;
        int32_t idx;
        int32_t v;
        uint32_t obj;
        uint8_t *vt;
        int32_t p2div;
        int32_t p3v;
        int32_t rem;
        uint32_t prod;

        tbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x2c);
        idx = (p2 == 2) ? 7 : 14;
        v = FIELD(int32_t, tbl, (uint32_t)idx * 8u + 0xcu);
        obj = CALL(ImageList_Get, self + 0x24, (uint32_t)(idx + 1));
        vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x38), (uint8_t *)(uintptr_t)obj, local_slot, p2_slot);
        p2div = (*p2_slot) / 5;
        *p2_slot = p2div;
        p3v = *p3_slot;
        rem = v % 1000;
        prod = ((uint32_t)p3v + 1u) * (uint32_t)p2div;
        return CALL(PointerGlide_StartIfKeysUsed, global, (uint32_t)rem, 400u,
                         prod + (uint32_t)rem - 1u);
    }

    if (p2 == 8) {
        uint8_t *tbl;
        int32_t p3v;

        tbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xb8);
        p3v = *p3_slot;
        if (p3v >= 2) {
            uint32_t idx;
            int32_t v;
            uint32_t obj;
            uint8_t *vt;
            int32_t p3n, p2n;
            uint32_t first, second, edx_arg;

            idx = (uint32_t)p3v - 1u;
            v = FIELD(int32_t, tbl, idx * 8u + 4u);
            obj = CALL(ImageList_Get, self + 0xb0, idx);
            vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x38), (uint8_t *)(uintptr_t)obj, p3_slot, p2_slot);
            p3n = *p3_slot;
            p2n = *p2_slot;
            first = (uint32_t)(v / 1000) + (uint32_t)(p3n / 2);
            second = (uint32_t)(v % 1000) + (uint32_t)(p2n / 2);
            edx_arg = (p2n < 0) ? 0xffffffffu : 0u;
            return CALL(PointerGlide_StartIfKeysUsed, global, edx_arg, first, second);
        } else {
            int32_t base;
            int32_t v, w;
            uint32_t first, second, edx_arg;

            base = GAME_VAR(int32_t, 0x5dbda0);
            v = FIELD(int32_t, tbl, (uint32_t)base * 8u + 0x14u);
            w = FIELD(int32_t, tbl, ((uint32_t)p3v + (uint32_t)base) * 8u + 4u);
            first = (uint32_t)(w / 1000) + (uint32_t)((v / 1000) / 2);
            second = (uint32_t)((v % 1000) / 2) + (uint32_t)(w % 1000);
            edx_arg = (uint32_t)(w % 1000);
            return CALL(PointerGlide_StartIfKeysUsed, global, edx_arg, first, second);
        }
    }

    if (p2 == 4) {
        int32_t p3v;
        p3v = *p3_slot;
        if (p3v < 0) {
            return (uint32_t)p3v;
        } else {
            uint8_t *tbl;
            uint32_t idx;
            int32_t v;
            uint32_t obj1, obj2, fn;
            uint8_t *vt;
            int32_t p3a, p3b, p3c;
            uint8_t *arr;
            int32_t p2n, lv;
            uint32_t first, second, edx_arg;

            tbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x2c);
            idx = (uint32_t)p3v + 0x23u;
            *p3_slot = (int32_t)idx;
            v = FIELD(int32_t, tbl, idx * 8u + 4u) + FIELD(int32_t, tbl, 0x114u);

            obj1 = FIELD(uint32_t, self, 0x74);
            vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)(uintptr_t)obj1, 0);
            fn = FIELD(uint32_t, vt, 0);
            CALL_THIS(fn, (uint8_t *)(uintptr_t)obj1, p3_slot);

            p3a = *p3_slot;
            vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, self + 0x24, 0);
            fn = FIELD(uint32_t, vt, 8);
            CALL_THIS(fn, self + 0x24, (uint32_t)p3a, 0xffffffffu);

            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x4c);
            p3b = *p3_slot;
            FIELD(uint32_t, arr, (uint32_t)p3b * 4u) = 0;

            p3c = *p3_slot;
            obj2 = FIELD(uint32_t,
                         (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x84),
                         (uint32_t)p3c * 8u + 4u);
            vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)(uintptr_t)obj2, 0);
            fn = FIELD(uint32_t, vt, 0x38);
            CALL_THIS(fn, (uint8_t *)(uintptr_t)obj2, p2_slot, local_slot);

            p2n = *p2_slot;
            lv = *local_slot;
            first = (uint32_t)(v / 1000) + (uint32_t)(p2n / 2);
            second = (uint32_t)(v % 1000) + (uint32_t)(lv / 2);
            edx_arg = (lv < 0) ? 0xffffffffu : 0u;
            return CALL(PointerGlide_StartIfKeysUsed, global, edx_arg, first, second);
        }
    }

    return (uint32_t)p2;
}
