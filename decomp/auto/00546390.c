#include "../decomp.h"

/* Parses a BMP header from a stream and stores the pixel data pointer and end address */
typedef struct BmpLoader BmpLoader;
struct BmpLoader {
    uint32_t unknown_00; /* 0x00 */
    void *data;          /* 0x04 */
    uint8_t *bits;       /* 0x08 */
    uint32_t data_end;   /* 0x0c */
};
_Static_assert(offsetof(BmpLoader, data) == 0x04 && offsetof(BmpLoader, bits) == 0x08 && offsetof(BmpLoader, data_end) == 0x0c, "BmpLoader");

GAME_FN(0x546390, THISCALL, uint32_t, BmpLoader_InitFromStream_546390, (BmpLoader *self, void *stream)) {
    uint32_t *vtbl = *(uint32_t **)stream;
    uint32_t data = CALL_THIS(vtbl[0x2c / 4], stream);
    self->data = (void *)data;

    vtbl = *(uint32_t **)stream;
    uint32_t size = CALL_THIS(vtbl[0x30 / 4], stream);

    if (size >= 0x36 && FIELD(uint16_t, self->data, 0) == 0x4d42) {
        self->bits = (uint8_t *)self->data + 0xe;
        self->data_end = (uint32_t)self->data + FIELD(uint32_t, self->data, 0xa);
        return 0;
    }

    self->data = NULL;
    return 1;
}
