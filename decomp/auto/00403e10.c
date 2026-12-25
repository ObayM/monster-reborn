#include "../types/anim.h"

/* builds a sound cue overlay for the other seat and puts it on the duel field */
GAME_FN(0x403e10, CDECLCALL, void, Sound_CreateEventObject, (uint32_t seat, uint32_t kind)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    if (seat != ((~Duel_Seats) & 1u)) {
        return;
    }

    SoundCue *cue = (SoundCue *)CALL(Mem_Alloc, 0x18u);
    if (cue == NULL) {
        CALL(DuelField_AddOverlay, 0u);
        return;
    }

    uint32_t id = 0x1000004b + (kind != 0);
    CALL(ScreenObject_Construct, (uint8_t *)cue, 1u);

    cue->sound = id;
    cue->next_sound = 0;
    cue->vtbl = ADDR(SoundCue_Vtable);

    if (id != 0) {
        CALL(Sound_Play, id, 0);
    } else {
        cue->busy = 0;
    }

    CALL(DuelField_AddOverlay, (uint32_t)cue);
}
