#include "../decomp.h"

/* maps three bytes through a 256-byte table selected by an index and sets the fourth byte to 0xff */
typedef struct ByteQuad ByteQuad;
struct ByteQuad {
    uint8_t b[4]; /* 0x00 */
};
_Static_assert(offsetof(ByteQuad, b) == 0, "ByteQuad");

GAME_FN(0x500af0, THISCALL, void, Pixel32_FadeOpaqueBgr, (ByteQuad *self, uint32_t tableIndex)) {
    uint32_t base = tableIndex << 8;
    uint8_t v;
    uint8_t mapped0;

    v = self->b[2];
    self->b[2] = ((const uint8_t *)0xa2ee04)[base + (uint32_t)v];

    v = self->b[1];
    self->b[1] = ((const uint8_t *)0xa2ee04)[base + (uint32_t)v];

    v = self->b[0];
    mapped0 = ((const uint8_t *)0xa2ee04)[base + (uint32_t)v];

    self->b[3] = 0xff;
    self->b[0] = mapped0;
}
