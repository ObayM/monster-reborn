#include "../decomp.h"

typedef struct ColorKey {
    uint32_t key;    /* 0x00 */
    uint32_t table;  /* 0x04 */
} ColorKey;
_Static_assert(offsetof(ColorKey, key) == 0 && offsetof(ColorKey, table) == 4, "ColorKey");

/* applies a per-channel palette delta to 3 bytes of out when the key's low 24 bits differ from in's */
GAME_FN(0x4ed240, THISCALL, void, Keyed24_MixOwnAlpha, (ColorKey *self, uint8_t *out, const uint8_t *in)) {
    if (((*(const uint32_t *)in ^ self->key) & 0xffffffu) != 0) {
        uint32_t idx = (uint32_t)*(const uint8_t *)(ADDR(Pixel_MulTable) + self->table + ((uint32_t)in[3] << 8)) << 9;
        uint32_t old = out[2];
        uint8_t v = *(const uint8_t *)(0x0060ef03u + idx + ((uint32_t)in[2] - old));
        out[2] = (uint8_t)(v + old);
        old = out[1];
        v = *(const uint8_t *)(0x0060ef03u + idx + ((uint32_t)in[1] - old));
        out[1] = (uint8_t)(v + old);
        old = out[0];
        v = *(const uint8_t *)(0x0060ef03u + idx + ((uint32_t)in[0] - old));
        out[0] = (uint8_t)(v + old);
    }
}
