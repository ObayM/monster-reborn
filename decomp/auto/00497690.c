#include "../types/canvas.h"

/* packs three parts into the key color, each part overwrites the low bits of the ones before it */
GAME_FN(0x497690, THISCALL, uint32_t, Canvas_SetKeyColor, (Canvas *self, uint32_t part1, uint32_t part2, uint32_t part3)) {
    uint32_t value = ((part1 & 0xff) << 8) | (part2 & 0xffff);
    value = (value << 8) | (part3 & 0xffffff);
    self->key_color = value;
    return 0;
}
