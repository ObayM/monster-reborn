#include "../types/mouse.h"

/* refreshes the button flags, then reports them as a bitmask */
GAME_FN(0x54af60, THISCALL, uint32_t, Mouse_Read, (Mouse *self, uint32_t a, uint32_t b, int32_t *out)) {
    CALL(Mouse_GetClientPos, self, a, b);
    *out = 0;
    if (self->right != 0) {
        *out = 1;
    }
    if (self->left != 0) {
        *out = *out + 2;
    }
    return 0;
}
