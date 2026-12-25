#include "../decomp.h"

/* Window message handler that mutes the sound while the window is inactive. */
GAME_FN(0x411b10, THISCALL, uint32_t, Game_OnActivate, (uint8_t *self, uint32_t arg0, uint32_t event_id, uint32_t value, uint32_t arg3)) {
    if (event_id == 0x86) {
        uint32_t eax = value;
        uint8_t old = self[0x1060];
        uint8_t new_value = (eax != 0) ? 1 : 0;
        eax = (eax & 0xffffff00u) | new_value;
        self[0x1060] = new_value;
        if (new_value != old) {
            CALL(Music_SetAudible, eax);
        }
    }
    return 0;
}
