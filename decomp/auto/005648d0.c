#include "../decomp.h"

GAME_FN(0x5648d0, THISCALL, uint32_t, TextSprite_Redraw, (void *self)) {
    uint32_t state = *(uint32_t *)((uint8_t *)self + 0xd8);
    switch (state) {
    case 1:
        return CALL(TextSprite_Draw, self);
    case 2:
        return CALL(TextSprite_Draw2x, self);
    case 3:
        return CALL(TextSprite_Draw4x, self);
    default:
        return 0;
    }
}
