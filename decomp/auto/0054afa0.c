#include "../types/mouse.h"

/* byte getter at offset 0x4 */
GAME_FN(0x54afa0, THISCALL, uint8_t, Mouse_IsRightDown, (Mouse *self)) {
    return self->right;
}
