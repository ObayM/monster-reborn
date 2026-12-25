#include "../decomp.h"

/* extracts a tagged 28-bit index and validates it against the current count */
GAME_FN(0x5c1a30, CDECLCALL, uint32_t, Music_GetIndex, (const uint32_t *p)) {
    uint32_t v = *p;
    if ((v & 0xf0000000u) != 0x20000000u) {
        return 0xffffffffu;
    }
    uint32_t idx = v & 0x0fffffffu;
    uint32_t count = CALL(Music_GetTrackCount);
    if ((int32_t)idx >= (int32_t)count) {
        return 0xffffffffu;
    }
    return idx;
}
