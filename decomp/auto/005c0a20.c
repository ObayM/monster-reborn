#include "../types/audio.h"

/* an entry is valid when it points at an object whose first dword is the effect tag */
GAME_FN(0x5c0a20, CDECLCALL, uint32_t, Sfx_IsEntryValid, (uint32_t *handle)) {
    uint32_t *obj = (uint32_t *)*handle;
    if (obj == NULL) return 0;
    return ((uint32_t)obj & 0xffffff00) | (uint32_t)(*obj == SFX_TAG);
}
