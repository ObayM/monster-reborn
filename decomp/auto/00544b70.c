#include "../types/font.h"

/* stores the font weight */
GAME_FN(0x544b70, THISCALL, void, Font_SetWeight, (Font *self, uint32_t value)) {
    self->weight = value;
}
