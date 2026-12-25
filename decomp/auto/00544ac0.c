#include "../types/font.h"

/* Swaps the values 3 and 4 before storing. */
GAME_FN(0x544ac0, THISCALL, void, Font_SetQuality, (Font *self, uint32_t mode)) {
    switch (mode) {
    case 0:
    case 1:
    case 2:
        self->quality = mode;
        break;
    case 3:
        self->quality = 4;
        break;
    case 4:
        self->quality = 3;
        break;
    }
}
