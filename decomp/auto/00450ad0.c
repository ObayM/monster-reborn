#include "../types/screen_effect.h"

/* draws the card being shown, with its size and fade following the effect's time */
GAME_FN(0x450ad0, THISCALL, uint32_t, ShowCardEffect_Draw, (ShowCardEffect *self, uint32_t target))
{
    struct {
        uint8_t unused[0x10];
        uint32_t slot;          /* 0x10 */
        int32_t width;          /* 0x14 */
        int32_t height;         /* 0x18 */
        int32_t size[2];        /* 0x1c */
        uint32_t unused_24;
        uint32_t target_vtbl;   /* 0x28 */
    } *scratch = (void *)guest_frame();

    int32_t time = self->activate.effect.time;
    int32_t scale = time < 0 ? Math_Cosines[time & 0x1ff] >> 9 : 0x80;
    int32_t alpha = time < 0x100 ? scale + scale : Math_Cosines[(time - 0x100) & 0x1ff] >> 8;

    Layout *pictures = CardArt_FullList;
    scratch->slot = self->card;
    VCALL(pictures->list.ref.obj, 0, &scratch->slot);
    uint32_t index = scratch->slot;
    VCALL(pictures, 8, index, -1);
    FIELD(uint32_t *, pictures, 0x28)[index] = 0;
    void *image = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
    VCALL(image, SURFACE_GET_SIZE, &scratch->width, &scratch->height);

    scratch->size[0] = scratch->width * scale >> 8;
    scratch->size[1] = scratch->height * scale >> 8;

    pictures = CardArt_FullList;
    scratch->slot = self->card;
    VCALL(pictures->list.ref.obj, 0, &scratch->slot);
    index = scratch->slot;
    VCALL(pictures, 8, index, -1);
    FIELD(uint32_t *, pictures, 0x28)[index] = 0;

    int32_t x = self->activate.x - scratch->size[0] / 2;
    int32_t y = self->activate.y - scratch->size[1] / 2;
    uint32_t vtbl = FIELD(uint32_t, target, 0);
    image = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
    scratch->target_vtbl = vtbl;
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW_FADED), target, image, x, y, alpha, 0, scratch->size, 0);

    time = self->activate.effect.time;
    if (time >= 0 && time <= 0x100)
        return CALL(ActivateEffect_Draw, self, target);
    return time;
}
