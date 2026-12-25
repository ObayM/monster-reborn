#include "../types/music.h"

/* Queues a track; it starts once the old one has faded out. */
GAME_FN(0x5c1480, CDECLCALL, uint32_t, Music_Request, (uint32_t *handle, uint32_t target)) {
    uint32_t track = *handle;

    if ((track & 0xf0000000u) != 0x20000000u) {
        return 0;
    }
    if ((track & 0x0fffffffu) >= CALL(Music_GetTrackCount)) {
        return 0;
    }

    if ((uint32_t)Music_Current == *handle && Music_Stream != 0) {
        StreamBuffer *stream = (StreamBuffer *)Music_Stream;
        if ((uint8_t)VCALL(stream, STREAMBUFFER_SILENCE) != 0) {
            return ADDR(Music_Tag);
        }
    }

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
    *slot = ADDR(Music_Tag);
    if ((uint8_t)CALL(Music_FadeOutSlot, slot, target) == 0) {
        return 0;
    }

    Music_Queued = *handle;
    return ADDR(Music_Tag);
}
