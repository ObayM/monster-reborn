#include "../decomp.h"

/* Queues a track; it starts once the old one has faded out. */
GAME_FN(0x5c1480, CDECLCALL, uint32_t, Music_Request, (uint32_t *handle, uint32_t arg2)) {
    uint32_t *h = handle;
    uint32_t a2 = arg2;
    uint32_t v = *h;
    uint32_t limit;
    uint32_t obj;
    uint32_t vt;
    uint32_t fn;
    uint32_t *slot;

    if ((v & 0xf0000000u) != 0x20000000u) {
        return 0;
    }

    limit = CALL(Music_GetTrackCount);
    if ((v & 0x0fffffffu) >= limit) {
        return 0;
    }

    if ((uint32_t)Music_Current == *h && Music_Stream != 0) {
        obj = Music_Stream;
        vt = *(uint32_t *)obj;
        fn = *(uint32_t *)(vt + 0x1c);
        if ((uint8_t)CALL_THIS(fn, obj) != 0) {
            return ADDR(Music_Tag);
        }
    }

    slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
    *slot = ADDR(Music_Tag);
    if ((uint8_t)CALL(Music_FadeOutSlot, slot, a2) == 0) {
        return 0;
    }

    Music_Queued = *h;
    return ADDR(Music_Tag);
}
