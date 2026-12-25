#include "../types/picture.h"

/* Wraps the source's memory in a stream and copies the picture into self->ole */
GAME_FN(0x5463e0, THISCALL, uint32_t, Picture_LoadOle, (Picture *self, void *src)) {
    uint32_t hGlobal = VCALL(src, 0x2c);
    uint32_t stream = (uint32_t)(uintptr_t)src;   /* the original reuses the argument */

    uint32_t hr = WIN32(CreateStreamOnHGlobal, hGlobal, 0, &stream);
    if ((int32_t)hr < 0) {
        VCALL(self, PICTURE_RELEASE);
        return 1;
    }

    uint32_t size = VCALL(src, 0x30);

    hr = WIN32(ord418, stream, size, 1, ADDR(Picture_IidIPicture), &self->ole);

    uint32_t stream_vtbl = FIELD(uint32_t, stream, 0);
    if ((int32_t)hr < 0) {
        CALL_STD(FIELD(uint32_t, stream_vtbl, 0x08), stream);
        VCALL(self, PICTURE_RELEASE);
        return 2;
    }

    CALL_STD(FIELD(uint32_t, stream_vtbl, 0x08), stream);
    return 0;
}
