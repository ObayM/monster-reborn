#include "../decomp.h"

/* Copies the low 3 bytes of *in to out if they differ from the low 3 bytes at *self. */
GAME_FN(0x4c7570, THISCALL, void, CopyLow24IfChanged_4c7570,
        (const uint32_t *self, uint8_t *out, const uint32_t *in))
{
    uint32_t d = *in;
    if (((d ^ *self) & 0xffffffu) != 0) {
        const uint8_t *src = (const uint8_t *)in;
        uint8_t b2 = src[2];
        uint8_t b1 = src[1];
        uint8_t b0 = src[0];
        out[0] = b0;
        out[1] = b1;
        out[2] = b2;
    }
}
