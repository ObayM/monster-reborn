#include "../types/keys.h"

/* per-frame counter at +0x9fc: reset to 0 if any of 0x34 inputs is active, else increments saturating at 0xff */
GAME_FN(0x479f90, THISCALL, uint32_t, TextKeys_Update, (uint8_t *self)) {
    CALL(KeyBindings_Update, self);
    for (int32_t action = 0; action < 0x34; action++) {
        uint32_t pressed = CALL(Keys_IsPressed, self, action);
        if ((uint8_t)pressed != 0) {
            ((TextKeys *)self)->idle_frames = 0;
            return pressed;
        }
    }
    uint32_t idle = ((TextKeys *)self)->idle_frames + 1;
    if (idle >= 0xff) {
        idle = 0xff;
    }
    ((TextKeys *)self)->idle_frames = idle;
    return idle;
}
