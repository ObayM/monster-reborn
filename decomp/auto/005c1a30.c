#include "../decomp.h"

/* extracts a tagged 28-bit index and validates it against the current track count */
GAME_FN(0x5c1a30, CDECLCALL, uint32_t, Music_GetIndex, (const uint32_t *p)) {
    uint32_t value = *p;
    if ((value & 0xf0000000) != 0x20000000) {
        return 0xffffffff;
    }
    uint32_t index = value & 0x0fffffff;
    if ((int32_t)index >= (int32_t)CALL(Music_GetTrackCount)) {
        return 0xffffffff;
    }
    return index;
}
