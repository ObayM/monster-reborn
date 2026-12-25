#include "../types/mouse.h"

/* reports two "just turned on" transition flags and latches the current input states */
GAME_FN(0x54afd0, THISCALL, void, Mouse_TakeNewPresses, (Mouse *self, uint8_t *outLeft, uint8_t *outRight)) {
    *outLeft = (self->old_left == 0 && self->left != 0);
    *outRight = (self->old_right == 0 && self->right != 0);
    self->old_left = self->left;
    self->old_right = self->right;
}
