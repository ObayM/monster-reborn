#include "../decomp.h"

/* Maps each color byte through a 256-byte slice of Pixel_MulTable and sets alpha to 255. */
typedef struct ByteQuad ByteQuad;
struct ByteQuad {
    uint8_t b[4];
};
_Static_assert(offsetof(ByteQuad, b) == 0, "ByteQuad");

GAME_FN(0x500af0, THISCALL, void, Pixel32_FadeOpaqueBgr, (ByteQuad *self, uint32_t tableIndex)) {
    uint32_t base = tableIndex << 8;
    uint8_t channel;
    uint8_t mappedFirst;

    channel = self->b[2];
    self->b[2] = Pixel_MulTable[base + (uint32_t)channel];

    channel = self->b[1];
    self->b[1] = Pixel_MulTable[base + (uint32_t)channel];

    channel = self->b[0];
    mappedFirst = Pixel_MulTable[base + (uint32_t)channel];

    self->b[3] = 0xff;
    self->b[0] = mappedFirst;
}
