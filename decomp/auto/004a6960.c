#include "../types/direct_input.h"

/* top bit of the key's byte in the current half of the key state */
GAME_FN(0x4a6960, THISCALL, uint32_t, DirectKeyboard_IsDown, (DirectKeyboard *self, uint32_t key)) {
    return self->keys.down[self->keys.current][key] >> 7;
}
