#include "../pictures.h"
#include "../types/place_marks.h"

/* the card lying on the spot, as far as this code looks at it */
typedef struct {
    uint8_t unknown_00[0x04];
    uint8_t flag;               /* 0x04  nothing is drawn while 0 */
    uint8_t unknown_05[0x2b];
    int32_t x;                  /* 0x30 */
    int32_t y;                  /* 0x34 */
} SpotCard;

/* Draws the card lying on the spot, spinning it in while the mark appears and out while it fades away. */
GAME_FN(0x4877f0, THISCALL, uint32_t, FusionMark_Draw, (FusionMark *self, uint32_t target)) {
    SpotCard *card = (SpotCard *)self->place;
    int32_t time = self->time;
    int32_t fade = time - 0x80;

    if (card->flag == 0) {
        return time;
    }

    int32_t x = card->x;
    int32_t y = card->y;
    uint8_t *frame = (uint8_t *)guest_frame();
    *(int32_t *)(frame + 0xc) = x;
    *(int32_t *)(frame + 0x10) = y;

    /* spin and size come from the cosine table: it spins up before 0x80 and away after it */
    uint32_t spin = self->angle;
    int32_t scale;
    int32_t alpha;

    if (fade < 0) {
        int32_t v = EASE(fade);
        spin += (v << 2) >> 16;
        scale = time << 9;
        alpha = (v * 160) >> 16;
    } else if (fade == 0) {
        spin += 4;
        scale = 0x10000;
        alpha = 0xa0;
    } else {
        int32_t half = fade / 2;
        spin += ((EASE(half - 0x80) << 2) >> 16) + 4;
        scale = fade < 0x80 ? 0x10000 : fade << 9;
        alpha = (EASE(half) * 176) >> 16;
    }
    self->angle = spin;

    /* reserve a picture slot and pick the loaded surface that goes with it */
    uint32_t *slot = (uint32_t *)(frame + 8);
    *slot = 0;
    void *ref = self->pictures.list.ref.obj;
    VCALL(ref, 0, slot);
    uint32_t index = *slot;

    VCALL(&self->pictures.list, 8, index, 0xffffffffu);
    FIELD(uint32_t *, &self->pictures.list, 0x28)[index] = 0;

    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    uint32_t surface = (uint32_t)images[index].ptr;
    uint32_t angle = 0u - spin;

    return CALL(Sprite_DrawBlendedRotated, target, surface, x, y, angle, scale, scale, alpha);
}
