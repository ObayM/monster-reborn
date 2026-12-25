#include "../types/movie.h"

/* the function at one slot of an interface's vtable */
static uint32_t stream_slot(uint32_t iface, uint32_t slot) {
    uint32_t vtable = FIELD(uint32_t, (void *)(uintptr_t)iface, 0);
    return FIELD(uint32_t, (void *)(uintptr_t)vtable, slot);
}

/* seeks to position * 10000 on the stream, stopping it first and returning it to its old state */
GAME_FN(0x54c860, THISCALL, uint32_t, Movie_Seek, (Movie *self, int32_t position))
{
    uint32_t iface = self->stream;
    uint32_t status, caps[2];

    if (iface == 0) {
        return 0xffffffff;
    }

    CALL_STD(stream_slot(iface, 0x18), iface, &status);

    iface = self->stream;
    CALL_STD(stream_slot(iface, 0x20), iface, caps);

    iface = self->stream;
    CALL_STD(stream_slot(iface, 0x1c), iface, 0u);

    iface = self->stream;
    uint32_t vtable = FIELD(uint32_t, (void *)(uintptr_t)iface, 0);

    uint64_t pos = GCALL_(guest_call64, CONV_STD, AT_Crt_Multiply64, position, position >> 31, 10000, 0);
    CALL_STD(FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x28), iface, (uint32_t)pos, (uint32_t)(pos >> 32));

    iface = self->stream;
    CALL_STD(stream_slot(iface, 0x20), iface, self->saved_time);

    iface = self->stream;
    return CALL_STD(stream_slot(iface, 0x1c), iface, status);
}
