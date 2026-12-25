#include "../types/audio.h"

/* Decode a handle: returns its index if the type nibble is 1 and index is below the global count, else -1 */
GAME_FN(0x5c0f00, CDECLCALL, uint32_t, Sfx_GetIndex, (uint32_t *handle)) {
    uint32_t value = *handle;
    if ((value & AUDIO_KIND_MASK) != AUDIO_EFFECT) {
        return 0xffffffff;
    }
    int32_t index = (int32_t)(value & 0xfff);
    if (index >= (int32_t)CALL(Sfx_GetCount)) {
        return 0xffffffff;
    }
    return (uint32_t)index;
}
