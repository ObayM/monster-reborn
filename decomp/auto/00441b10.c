#include "../decomp.h"

/* initializes an object's placement state and lays out its entries in a loop */
GAME_FN(0x441b10, THISCALL, void, RitualDialog_Draw, (void *self, uint32_t arg))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t objA, vtbl, fn, retObj, arr, obj;
    uint32_t slot18, slot20, count, product, high, ecxVal, cond;
    int32_t delta, base;
    uint32_t i, countNow, coord, y, offset;

    CALL(Dialog_Draw, self, arg);

    if (FIELD(uint32_t, self, 0x14) != 0) {
        return;
    }

    objA = FIELD(uint32_t, self, 0x138);
    FIELD(uint32_t, frame, 0x10) = 0;
    vtbl = FIELD(uint32_t, (void *)(uintptr_t)objA, 0);
    fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0);
    CALL_THIS(fn, (void *)(uintptr_t)objA, (void *)(frame + 0x10));

    fx:
    vtbl = FIELD(uint32_t, self, 0xe8);
    fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 8);
    CALL_THIS(fn, (uint8_t *)self + 0xe8, FIELD(uint32_t, frame, 0x10), 0xffffffffu);

    arr = FIELD(uint32_t, self, 0x110);
    FIELD(uint32_t, (void *)(uintptr_t)arr, FIELD(uint32_t, frame, 0x10) * 4u) = 0;

    arr = FIELD(uint32_t, self, 0x148);
    obj = FIELD(uint32_t, (void *)(uintptr_t)arr, FIELD(uint32_t, frame, 0x10) * 8u + 4u);
    vtbl = FIELD(uint32_t, (void *)(uintptr_t)obj, 0);
    fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x38);
    CALL_THIS(fn, (void *)(uintptr_t)obj, (void *)(frame + 0x20), (void *)(frame + 0x24));

    vtbl = FIELD(uint32_t, self, 0x48);
    fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 8);
    retObj = CALL_THIS(fn, (uint8_t *)self + 0x48);

    vtbl = FIELD(uint32_t, (void *)(uintptr_t)retObj, 0);
    fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x38);
    CALL_THIS(fn, (void *)(uintptr_t)retObj, (void *)(frame + 0x18), (void *)(frame + 0x2c));

    slot18 = FIELD(uint32_t, frame, 0x18);
    slot20 = FIELD(uint32_t, frame, 0x20);
    count = FIELD(uint32_t, self, 0x174);

    delta = (int32_t)(slot18 - slot20);
    base = (int32_t)(slot20 + 2u);
    product = count * (uint32_t)base;

    FIELD(uint32_t, frame, 0x1c) = (uint32_t)base;
    if (delta < (int32_t)product) {
        FIELD(uint32_t, frame, 0x1c) = (uint32_t)(delta / (int32_t)count);
    }

    if ((int32_t)count <= 0) {
        return;
    }

    FIELD(uint32_t, frame, 0x14) = 0;
    i = 0;

    do {
        int32_t half18 = (int32_t)FIELD(uint32_t, frame, 0x18) / 2;
        coord = FIELD(uint32_t, self, 0x1c) - (uint32_t)half18
              + FIELD(uint32_t, frame, 0x14);

        {
            int32_t half30 = (int32_t)FIELD(uint32_t, self, 0x30) / 2;
            int32_t half24 = (int32_t)FIELD(uint32_t, frame, 0x24) / 2;
            y = (uint32_t)half30 - (uint32_t)half24
              + FIELD(uint32_t, self, 0x20) - 0x19u;
        }

        FIELD(uint32_t, frame, 0x28) = y;

        high = CALL(Ritual_LevelsLeft);
        ecxVal = FIELD(uint32_t, self, 0x174) - high;
        cond = ((int32_t)i >= (int32_t)ecxVal) ? 1u : 0u;

        objA = FIELD(uint32_t, self, 0x138);
        FIELD(uint32_t, frame, 0x10) = cond;
        vtbl = FIELD(uint32_t, (void *)(uintptr_t)objA, 0);
        fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0);
        CALL_THIS(fn, (void *)(uintptr_t)objA, (void *)(frame + 0x10));

        vtbl = FIELD(uint32_t, self, 0xe8);
        fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 8);
        CALL_THIS(fn, (uint8_t *)self + 0xe8, FIELD(uint32_t, frame, 0x10), 0xffffffffu);

        arr = FIELD(uint32_t, self, 0x110);
        FIELD(uint32_t, (void *)(uintptr_t)arr, FIELD(uint32_t, frame, 0x10) * 4u) = 0;

        y = FIELD(uint32_t, frame, 0x28);
        vtbl = FIELD(uint32_t, (void *)(uintptr_t)arg, 0);

        arr = FIELD(uint32_t, self, 0x148);
        obj = FIELD(uint32_t, (void *)(uintptr_t)arr,
                    FIELD(uint32_t, frame, 0x10) * 8u + 4u);
        fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 8);
        CALL_THIS(fn, (void *)(uintptr_t)arg, obj, coord, y, 0, 0, 0);

        offset = FIELD(uint32_t, frame, 0x14) + FIELD(uint32_t, frame, 0x1c);
        countNow = FIELD(uint32_t, self, 0x174);
        i++;
        FIELD(uint32_t, frame, 0x14) = offset;
    } while ((int32_t)i < (int32_t)countNow);
}
