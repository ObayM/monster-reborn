#include "../decomp.h"

/* remembers the key that went down and captures the full keyboard state for later */
GAME_FN(0x47a010, THISCALL, uint32_t, Keyboard_OnMessage,
        (uint8_t *self, uint32_t arg1, uint32_t msg, uint32_t key, uint32_t arg4))
{
    if (msg == 0x100) {
        FIELD(uint32_t, self, 0x0c) = 0x100;
        FIELD(uint32_t, self, 0x10) = key;
        WIN32(GetKeyboardState, self + 0x14);
    }
    return 0;
}
