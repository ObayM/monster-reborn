#include "../decomp.h"

/* draws the sprite with the routine its mode field asks for */
GAME_FN(0x5648d0, THISCALL, uint32_t, TextSprite_Redraw, (void *self)) {
    switch (FIELD(uint32_t, self, 0xd8)) {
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
