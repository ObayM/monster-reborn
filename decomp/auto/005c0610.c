#include "../decomp.h"

/* goes on with fading each sound and takes out the ones that are done.
   The entry layout (SfxEntry): 1 sound, 3 cooldown, 4 fade frames left, 5 fade step */
GAME_FN(0x5c0610, CDECLCALL, uint8_t, Sfx_UpdateFades, (void)) {
    for (int32_t i = 0; i < (int32_t)CALL(Sfx_GetCount); i++) {
        uint32_t *entry = (uint32_t *)(Sfx_Entries + i * 0x18);
        if (entry[3]) entry[3]--;
        if (!entry[4]) continue;
        uint32_t *sound = (uint32_t *)entry[1];
        int32_t volume = CALL_THIS(FIELD(uint32_t, *sound, 0x38), sound) + entry[5];
        volume = volume < -10000 ? -10000 : volume > 0 ? 0 : volume;
        sound = (uint32_t *)entry[1];
        CALL_THIS(FIELD(uint32_t, *sound, 0x34), sound, volume);
        if (!--entry[4]) CALL(Sfx_StopEntry, &entry);
    }
    return 1;
}
