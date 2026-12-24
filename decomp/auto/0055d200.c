#include "../decomp.h"

/* allocates a new buffer, copies a stored vector into it at an offset, and replaces the old buffer */
GAME_FN(0x55d200, THISCALL, uint32_t, Buffer_ResizeCopy_55d200, (void *self, uint32_t param))
{
    uint32_t size = param * 4;
    if ((int32_t)size < 0) {
        size = 0;
    }
    uint32_t base = CALL_CDECL(0x54a1d0, size);
    uint32_t result = base + ((param >> 2) << 2);

    uint32_t src = FIELD(uint32_t, self, 0x10);
    uint32_t end = FIELD(uint32_t, self, 0x20) + 4;
    uint32_t dst = result;

    while (src != end) {
        FIELD(uint32_t, dst, 0) = FIELD(uint32_t, src, 0);
        src += 4;
        dst += 4;
    }

    CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0x24));
    FIELD(uint32_t, self, 0x24) = base;
    FIELD(uint32_t, self, 0x28) = param;

    return result;
}
