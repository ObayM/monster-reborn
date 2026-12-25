#include "../types/keys.h"

/* per-frame counter: increments, resets to 0 once any of the 88 actions reports a held key */
GAME_FN(0x479af0, THISCALL, void, GameKeys_Update, (GameKeys *self)) {
    CALL(KeyBindings_Update, self);
    self->idle_frames = self->idle_frames + 1;
    for (int32_t i = 0; i < 88; i++) {
        if ((uint8_t)CALL(Keys_IsHeld, self, i) != 0) {
            self->idle_frames = 0;
            return;
        }
    }
}
