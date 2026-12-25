#include "../types/std.h"

/* Parses a BMP header from a stream and stores the pixel data pointer and end address */
typedef struct BmpLoader BmpLoader;
struct BmpLoader {
    uint32_t unknown_00; /* 0x00 */
    void *data;          /* 0x04 */
    uint8_t *bits;       /* 0x08 */
    uint32_t data_end;   /* 0x0c */
};
_Static_assert(offsetof(BmpLoader, data) == 0x04, "BmpLoader.data");
_Static_assert(offsetof(BmpLoader, bits) == 0x08 && offsetof(BmpLoader, data_end) == 0x0c, "BmpLoader");

GAME_FN(0x546390, THISCALL, uint32_t, Picture_LoadBmp, (BmpLoader *self, void *stream)) {
    self->data = (void *)VCALL(stream, 0x2c);

    uint32_t size = VCALL(stream, 0x30);

    if (size >= 0x36 && FIELD(uint16_t, self->data, 0) == 0x4d42) {
        self->bits = (uint8_t *)self->data + 0xe;
        self->data_end = (uint32_t)self->data + FIELD(uint32_t, self->data, 0xa);
        return 0;
    }

    self->data = NULL;
    return 1;
}
