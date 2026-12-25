#include "../decomp.h"

/* Window message handler that mutes the sound while the window is inactive. */
GAME_FN(0x411b10, THISCALL, uint32_t, Game_OnActivate, (uint8_t *self, uint32_t arg0, uint32_t event_id, uint32_t activated, uint32_t arg3)) {
    if (event_id == 0x86) {
        uint32_t audible = activated;
        uint8_t was_audible = self[0x1060];
        uint8_t now_audible = (audible != 0) ? 1 : 0;
        audible = (audible & 0xffffff00u) | now_audible;
        self[0x1060] = now_audible;
        if (now_audible != was_audible) {
            CALL(Music_SetAudible, audible);
        }
    }
    return 0;
}
