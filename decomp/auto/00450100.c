#include "../pictures.h"
#include "../types/screen_effect.h"

/* shakes the canvas in, then draws the burst picture for the spot */
GAME_FN(0x450100, THISCALL, void, SpSummonEffect_Draw, (SpSummonEffect *self, uint32_t target)) {
    struct {
        uint8_t unused[0x0c];
        int32_t height;         /* 0x0c */
        int32_t width;          /* 0x10 */
        uint32_t unused_14;
        int32_t slot;           /* 0x18 */
    } *scratch = (void *)guest_frame();

    if (self->effect.time >= 0x40 && self->effect.time < 0x140) {
        VCALL(&self->canvas, SURFACE_GET_SIZE, &scratch->width, &scratch->height);
        uint32_t limit = 0x100 - (Math_Cosines[(self->effect.time - 0xc0) & 0x1ff] >> 13);
        int32_t x = self->x - scratch->width / 2;
        int32_t y = self->y - scratch->height / 2;
        CALL(Wipe_JitterRows, target, &self->canvas, x, y, limit, 0, 0xff, 0);
    }

    if (self->effect.time < 0xc0) {
        CardSpot *spot = (CardSpot *)&self->spot;
        scratch->slot = self->effect.time / 16 % 4 + spot->defense * 4;
        uint32_t image = picture(&self->pictures, &scratch->slot);
        VCALL(image, SURFACE_GET_SIZE, &scratch->width, &scratch->height);

        int32_t alpha = Math_Cosines[(self->effect.time - 0x60) & 0x1ff] >> 8;
        if (alpha > 0xff)
            alpha = 0xff;

        int32_t x = self->x - scratch->width / 2;
        int32_t y = self->y - scratch->height / 2;
        DRAW_FADED(target, image, x, y, alpha, 0, 0);
    }
}
