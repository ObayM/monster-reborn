#include "../pictures.h"
#include "../types/place_marks.h"

/* Draws the card lying on the spot, spinning it in while the mark appears and out while it fades away. */
GAME_FN(0x4877f0, THISCALL, uint32_t, FusionMark_Draw, (FusionMark *self, uint32_t target)) {
    void *card = (void *)self->place;
    int32_t time = self->time;
    int32_t fade = time - 0x80;

    if (FIELD(uint8_t, card, 0x4) == 0) {
        return time;
    }

    int32_t x = FIELD(int32_t, card, 0x30);
    int32_t y = FIELD(int32_t, card, 0x34);
    uint8_t *frame = (uint8_t *)guest_frame();
    *(int32_t *)(frame + 0xc) = x;
    *(int32_t *)(frame + 0x10) = y;

    /* spin and size come from the cosine table: it spins up before 0x80 and away after it */
    uint32_t spin = self->angle;
    int32_t scale;
    int32_t alpha;

    if (fade < 0) {
        int32_t v = Math_Cosines[fade & 0x1ff];
        spin += (v << 2) >> 16;
        scale = time << 9;
        alpha = (v * 160) >> 16;
    } else if (fade == 0) {
        spin += 4;
        scale = 0x10000;
        alpha = 0xa0;
    } else {
        int32_t half = fade / 2;
        int32_t v = Math_Cosines[(half - 0x80) & 0x1ff];
        spin += ((v << 2) >> 16) + 4;
        scale = fade < 0x80 ? 0x10000 : fade << 9;
        v = Math_Cosines[half & 0x1ff];
        alpha = (v * 176) >> 16;
    }
    self->angle = spin;

    /* reserve a picture slot and pick the loaded surface that goes with it */
    uint32_t *slot = (uint32_t *)(frame + 8);
    *slot = 0;
    void *ref = self->pictures.list.ref.obj;
    CALL_THIS(*(uint32_t *)*(uint32_t *)ref, ref, slot);
    uint32_t index = *slot;

    uint32_t listVtbl = self->pictures.list.vtbl;
    uint32_t getImage = *(uint32_t *)(uintptr_t)(listVtbl + 8);
    CALL_THIS(getImage, (uint32_t)(uintptr_t)&self->pictures.list, index, 0xffffffffu);

    uint32_t *pictureFlags = FIELD(uint32_t *, self, 0x4c);
    pictureFlags[index] = 0;

    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    uint32_t picture = (uint32_t)images[index].ptr;
    uint32_t angle = 0u - spin;

    return CALL(Sprite_DrawBlendedRotated, target, picture, x, y, angle, scale, scale, alpha);
}
