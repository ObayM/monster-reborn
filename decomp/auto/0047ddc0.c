#include "../types/card_album.h"

/* checks whether point (x, y) lies inside a rectangle derived from entry `idx` */
GAME_FN(0x47ddc0, THISCALL, uint8_t, CardAlbum_IsInButton, (CardAlbum *self, int32_t x, int32_t y, int32_t idx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    Layout *pictures = &self->pictures;
    uint32_t *names = (uint32_t *)pictures->list.names;
    int32_t packed = (int32_t)names[idx * 2 + 1];
    void *ref_object = pictures->list.ref.obj;

    FIELD(uint32_t, frame, 0x1c) = (uint32_t)idx;
    VCALL(ref_object, 0, frame + 0x1c);
    idx = FIELD(int32_t, frame, 0x1c);

    VCALL(pictures, 8, idx, -1);
    uint32_t *picture_flags = FIELD(uint32_t *, pictures, 0x28);
    picture_flags[idx] = 0;

    OwnedPtr *images = (OwnedPtr *)pictures->list.images.first;
    /* the size call answers through those two slots */
    VCALL(images[idx].ptr, SURFACE_GET_SIZE, frame + 8, frame + 0xc);

    int32_t left = packed / 1000;
    if (x < left) return 0;
    int32_t right = left + FIELD(int32_t, frame, 8);
    if (x >= right) return 0;

    int32_t top = packed % 1000;
    if (y < top) return 0;
    int32_t bottom = top + FIELD(int32_t, frame, 0xc);
    if (y >= bottom) return 0;
    return 1;
}
