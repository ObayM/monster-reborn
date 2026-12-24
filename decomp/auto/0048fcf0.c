#include "../decomp.h"

/* Locks a DirectSound buffer, zeroes the locked region, and unlocks it; recovers from a lost buffer and reports status. */
GAME_FN(0x48fcf0, THISCALL, uint32_t, DirectSound_LockAndClear_48fcf0, (void *self))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile uint32_t *slotBytes = (volatile uint32_t *)(frame + 4);
    volatile uint32_t *slotPtr = (volatile uint32_t *)(frame + 8);
    uint32_t obj, bytes, vtbl, fn;
    uint32_t count, addr, i;
    int32_t hr;

    *slotPtr = 0;
    obj = FIELD(uint32_t, self, 0x8);
    bytes = FIELD(uint32_t, self, 0x1c);
    *slotBytes = 0;

    vtbl = FIELD(uint32_t, (void *)(uint32_t)obj, 0);
    fn = FIELD(uint32_t, (void *)(uint32_t)vtbl, 0x2c);
    hr = (int32_t)CALL_STD(fn, obj, 0, bytes,
                           (uint32_t)(frame + 8), (uint32_t)(frame + 4),
                           0, 0, 0);

    if ((uint32_t)hr == 0x88780096u) {
        CALL_THIS(0x4a6cb0, FIELD(uint32_t, self, 0x4));

        obj = FIELD(uint32_t, self, 0x8);
        vtbl = FIELD(uint32_t, (void *)(uint32_t)obj, 0);
        fn = FIELD(uint32_t, (void *)(uint32_t)vtbl, 0x50);
        CALL_STD(fn, obj);

        obj = FIELD(uint32_t, self, 0x8);
        vtbl = FIELD(uint32_t, (void *)(uint32_t)obj, 0);
        bytes = FIELD(uint32_t, self, 0x1c);
        fn = FIELD(uint32_t, (void *)(uint32_t)vtbl, 0x2c);
        hr = (int32_t)CALL_STD(fn, obj, 0, bytes,
                               (uint32_t)(frame + 8), (uint32_t)(frame + 4),
                               0, 0, 0);
    }

    if (hr < 0) {
        obj = FIELD(uint32_t, self, 0x8);
        vtbl = FIELD(uint32_t, (void *)(uint32_t)obj, 0);
        fn = FIELD(uint32_t, (void *)(uint32_t)vtbl, 0x48);
        CALL_STD(fn, obj);
        return 1;
    }

    count = *slotBytes;
    addr = *slotPtr;

    i = count >> 2;
    while (i != 0) {
        *(uint32_t *)(uint32_t)addr = 0;
        addr += 4;
        --i;
    }
    i = count & 3;
    while (i != 0) {
        *(uint8_t *)(uint32_t)addr = 0;
        addr += 1;
        --i;
    }

    obj = FIELD(uint32_t, self, 0x8);
    count = *slotBytes;
    addr = *slotPtr;
    vtbl = FIELD(uint32_t, (void *)(uint32_t)obj, 0);
    fn = FIELD(uint32_t, (void *)(uint32_t)vtbl, 0x4c);
    hr = (int32_t)CALL_STD(fn, obj, addr, count, 0, 0);

    return (hr >= 0) ? 0u : 2u;
}
