#include "../types/picture.h"

/* Wraps the source's memory in a stream and copies the picture into self->ole */
GAME_FN(0x5463e0, THISCALL, uint32_t, Picture_LoadOle, (Picture *self, void *src)) {
    uint32_t src_vtbl = FIELD(uint32_t, src, 0);
    uint32_t hGlobal = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)src_vtbl, 0x2c), src);
    uint32_t stream = (uint32_t)(uintptr_t)src;   /* the original reuses the argument */

    uint32_t hr = WIN32(CreateStreamOnHGlobal, hGlobal, 0, &stream);
    if ((int32_t)hr < 0) {
        uint32_t self_vtbl = FIELD(uint32_t, self, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)self_vtbl, 0x10), self);
        return 1;
    }

    uint32_t src_vtbl2 = FIELD(uint32_t, src, 0);
    uint32_t size = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)src_vtbl2, 0x30), src);

    hr = WIN32(ord418, stream, size, 1, ADDR(Picture_IidIPicture), &self->ole);

    uint32_t stream_vtbl = FIELD(uint32_t, (uint8_t *)(uintptr_t)stream, 0);
    if ((int32_t)hr < 0) {
        CALL_STD(FIELD(uint32_t, (uint8_t *)(uintptr_t)stream_vtbl, 0x08), stream);
        uint32_t self_vtbl2 = FIELD(uint32_t, self, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)self_vtbl2, 0x10), self);
        return 2;
    }

    CALL_STD(FIELD(uint32_t, (uint8_t *)(uintptr_t)stream_vtbl, 0x08), stream);
    return 0;
}
