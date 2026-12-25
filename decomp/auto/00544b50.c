#include "../types/font.h"

/* stores the background color */
GAME_FN(0x544b50, THISCALL, void, Font_SetBackColor, (Font *self, uint32_t value)) {
    self->back_color = value;
}
