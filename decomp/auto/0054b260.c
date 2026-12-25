#include "../types/mouse.h"

/* writes 1 to out_right and out_left for each button that was pressed last frame and is up now */
GAME_FN(0x54b260, THISCALL, uint32_t, MouseState_GetReleases, (MouseState *self, uint8_t *out_left, uint8_t *out_right)) {
    *out_right = (self->mouse.old_right != 0 && self->right_now == 0);

    if (self->mouse.old_left != 0 && self->left_now == 0) {
        *out_left = 1;
        return 1;
    }

    *out_left = 0;
    return 0;
}
