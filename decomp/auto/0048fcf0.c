#include "../types/music.h"

/* Locks a DirectSound buffer, zeroes the locked region, and unlocks it; recovers from a lost buffer and reports status. */
GAME_FN(0x48fcf0, THISCALL, uint32_t, StreamBuffer_Silence, (StreamBuffer *self))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile uint32_t *locked_bytes = (volatile uint32_t *)(frame + 4);
    volatile uint32_t *locked_ptr = (volatile uint32_t *)(frame + 8);

    *locked_ptr = 0;
    uint32_t buffer = self->buffer;
    uint32_t bytes = self->size;
    *locked_bytes = 0;

    uint32_t vtable = *(uint32_t *)(uintptr_t)buffer;
    uint32_t fn = *(uint32_t *)(uintptr_t)(vtable + 0x2c);
    int32_t hr = (int32_t)CALL_STD(fn, buffer, 0, bytes,
                                   (uint32_t)(frame + 8), (uint32_t)(frame + 4), 0, 0, 0);

    if ((uint32_t)hr == 0x88780096) {
        CALL(DirectSound_IsReady, self->device);

        buffer = self->buffer;
        vtable = *(uint32_t *)(uintptr_t)buffer;
        fn = *(uint32_t *)(uintptr_t)(vtable + 0x50);
        CALL_STD(fn, buffer);

        buffer = self->buffer;
        vtable = *(uint32_t *)(uintptr_t)buffer;
        bytes = self->size;
        fn = *(uint32_t *)(uintptr_t)(vtable + 0x2c);
        hr = (int32_t)CALL_STD(fn, buffer, 0, bytes,
                               (uint32_t)(frame + 8), (uint32_t)(frame + 4), 0, 0, 0);
    }

    if (hr < 0) {
        buffer = self->buffer;
        vtable = *(uint32_t *)(uintptr_t)buffer;
        fn = *(uint32_t *)(uintptr_t)(vtable + 0x48);
        CALL_STD(fn, buffer);
        return 1;
    }

    uint32_t count = *locked_bytes;
    uint32_t addr = *locked_ptr;
    for (uint32_t i = count >> 2; i != 0; --i) {
        *(uint32_t *)(uintptr_t)addr = 0;
        addr += 4;
    }
    for (uint32_t i = count & 3; i != 0; --i) {
        *(uint8_t *)(uintptr_t)addr = 0;
        addr += 1;
    }

    buffer = self->buffer;
    count = *locked_bytes;
    addr = *locked_ptr;
    vtable = *(uint32_t *)(uintptr_t)buffer;
    fn = *(uint32_t *)(uintptr_t)(vtable + 0x4c);
    hr = (int32_t)CALL_STD(fn, buffer, addr, count, 0, 0);

    return (hr >= 0) ? 0u : 2u;
}
