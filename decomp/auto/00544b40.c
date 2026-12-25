#include "../types/font.h"

GAME_FN(0x544b40, THISCALL, uint32_t, Font_SetShadowColor, (Font *self, uint32_t value)) {
    self->color1 = value;
    return value;
}
