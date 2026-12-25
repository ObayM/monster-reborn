#include "../types/text_layout.h"

GAME_FN(0x47b6d0, THISCALL, uint32_t, TextBox_GetSurface, (TextBox *self)) {
    return (uint32_t)&self->surface;
}
