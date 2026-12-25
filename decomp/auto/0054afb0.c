#include "../types/mouse.h"

/* byte getter at offset 0x5 */
GAME_FN(0x54afb0, THISCALL, uint8_t, Mouse_IsLeftDown, (Mouse *self)) {
    return self->left;
}
