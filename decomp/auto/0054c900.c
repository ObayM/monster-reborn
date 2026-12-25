#include "../types/movie.h"

/* reads the stream's 64-bit duration and returns it divided by 10000 */
GAME_FN(0x54c900, THISCALL, uint32_t, Movie_GetDuration, (Movie *self)) {
    uint32_t iface = self->stream;
    if (iface == 0) {
        return 0xffffffff;
    }

    uint32_t vtbl = *(uint32_t *)iface;
    uint32_t fn = *(uint32_t *)(vtbl + 0x24);
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL_THIS(fn, vtbl, iface, frame);

    uint32_t hi = *(uint32_t *)(frame + 4);
    uint32_t lo = *(uint32_t *)frame;
    return CALL(Crt_DivideI64, lo, hi, 10000, 0);
}
