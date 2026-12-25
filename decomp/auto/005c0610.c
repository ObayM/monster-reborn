#include "../decomp.h"

/* goes on with fading each sound and takes out the ones that are done */
GAME_FN(0x5c0610, CDECLCALL, uint8_t, Sfx_UpdateFades, (void))
{
    for (int32_t i = 0; i < (int32_t)CALL(Sfx_GetCount); i++) { uint32_t *sound = (uint32_t *)(Sfx_Entries + i * 0x18); if (sound[3]) sound[3]--; if (!sound[4]) continue; uint32_t *obj = (uint32_t *)sound[1]; int32_t volume = CALL_THIS(FIELD(uint32_t, *obj, 0x38), obj) + sound[5]; volume = volume < -10000 ? -10000 : volume > 0 ? 0 : volume; obj = (uint32_t *)sound[1]; CALL_THIS(FIELD(uint32_t, *obj, 0x34), obj, volume); if (!--sound[4]) CALL(Sfx_StopEntry, &sound); }
    return 1;
}
