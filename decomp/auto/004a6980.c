#include "../types/direct_input.h"

/* Down now and not in the update before. */
GAME_FN(0x4a6980, THISCALL, uint32_t, DirectKeyboard_IsPressed, (DirectKeyboard *self, uint32_t key)) {
    uint32_t page = self->keys.current << 8;
    uint8_t *keys = self->keys.down[0];   /* both halves in one run: the current one starts at page */
    if ((keys[page + key] & 0x80) == 0)
        return page;
    uint8_t before = keys[0x100 - page + key];
    return page | ((uint8_t)~before >> 7);
}
