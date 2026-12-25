#include "../types/font.h"

GAME_FN(0x544b30, THISCALL, uint32_t, Font_SetColor, (Font *self, uint32_t value)) {
    self->color2 = value;
    return value;
}
