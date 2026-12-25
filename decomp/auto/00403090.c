#include "../types/anim.h"

/* Plays the queued sound once the current one has finished, or stops being busy. */
GAME_FN(0x403090, THISCALL, void, SoundCue_Update, (SoundCue *self)) {
    if ((uint8_t)CALL(Audio_IsFinished, self->sound) != 0) {
        uint32_t next = self->next_sound;
        if (next != 0) {
            self->next_sound = 0;
            self->sound = next;
            CALL(Sound_Play, next, 0);
        } else {
            self->busy = 0;
        }
    }
}
