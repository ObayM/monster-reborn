#include "../decomp.h"

typedef struct ColorKey {
    uint32_t key;    /* 0x00 */
    uint32_t table;  /* 0x04 */
} ColorKey;
_Static_assert(offsetof(ColorKey, key) == 0 && offsetof(ColorKey, table) == 4, "ColorKey");

/* applies a per-channel palette delta to 3 bytes of out when the key's low 24 bits differ from in's */
GAME_FN(0x4ed240, THISCALL, void, Keyed24_MixOwnAlpha, (ColorKey *self, uint8_t *out, const uint8_t *in)) {
    if ((*(const uint32_t *)in ^ self->key) & 0xffffff) {
        uint32_t row = (uint32_t)Pixel_MulTable[self->table + (in[3] << 8)] << 9;
        uint8_t old = out[2];
        out[2] = *(const uint8_t *)(ADDR(Pixel_DiffTable) + row + (uint32_t)in[2] - old) + old;
        row += ADDR(Pixel_DiffTable);
        old = out[1];
        out[1] = *(const uint8_t *)(row + (uint32_t)in[1] - old) + old;
        old = out[0];
        out[0] = *(const uint8_t *)(row + (uint32_t)in[0] - old) + old;
    }
}
