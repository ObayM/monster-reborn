#include "../types/screen_effect.h"

/* arithmetic right shift, what a shift on a signed value should be */
static int32_t Sar32(int32_t v, unsigned n)
{
    n &= 31;
    if (v < 0) return (int32_t)~(~(uint32_t)v >> n);
    return (int32_t)((uint32_t)v >> n);
}

/* draws the two card pictures with the activation canvas between them */
GAME_FN(0x4505d0, THISCALL, uint32_t, ActivateEffect_Draw, (ActivateEffect *self, uint32_t screen))
{
    int32_t height, width;
    int32_t alpha;
    uint32_t slot;
    int32_t scale;
    uint32_t fn, image_pool, index, image, angle_index;

    fn = *(uint32_t *)(self->canvas.vtbl + SURFACE_GET_SIZE);
    CALL_THIS(fn, &self->canvas, (uint32_t)&width, (uint32_t)&height);

    angle_index = ((uint32_t)self->effect.time - 0x80) & 0x1ff;
    scale = Math_Cosines[angle_index];

    if ((int32_t)((uint32_t)scale & 0xffffff00u) < 0x10000)
        alpha = Sar32(scale, 8);
    else
        alpha = 0xff;

    image_pool = (uint32_t)self->pictures.list.ref.obj;
    slot = (uint32_t)self->is_monster * 2 + 1;
    fn = *(uint32_t *)(*(uint32_t *)image_pool);
    CALL_THIS(fn, (uint8_t *)image_pool, (uint32_t)&slot);
    index = slot;
    fn = *(uint32_t *)(self->pictures.list.vtbl + 8);
    CALL_THIS(fn, &self->pictures.list, index, 0xffffffffu);
    *(uint32_t *)(FIELD(uint32_t, self, 0x48) + index * 4) = 0;
    image = (uint32_t)((OwnedPtr *)self->pictures.list.images.first)[index].ptr;
    CALL(Sprite_DrawBlendedRotated, screen, image, self->x, self->y, self->effect.time / 2,
         scale, scale, alpha);

    {
        int32_t y = self->y - height / 2;
        int32_t x = self->x - width / 2;
        fn = *(uint32_t *)(*(uint32_t *)screen + SURFACE_DRAW_FADED);
        CALL_THIS(fn, (uint8_t *)screen, (uint32_t)&self->canvas, (uint32_t)x, (uint32_t)y,
                  (uint32_t)Sar32(scale, 9), 0, 0, 0);
    }

    image_pool = (uint32_t)self->pictures.list.ref.obj;
    slot = (uint32_t)self->is_monster * 2;
    fn = *(uint32_t *)(*(uint32_t *)image_pool);
    CALL_THIS(fn, (uint8_t *)image_pool, (uint32_t)&slot);
    index = slot;
    fn = *(uint32_t *)(self->pictures.list.vtbl + 8);
    CALL_THIS(fn, &self->pictures.list, index, 0xffffffffu);
    *(uint32_t *)(FIELD(uint32_t, self, 0x48) + index * 4) = 0;
    image = (uint32_t)((OwnedPtr *)self->pictures.list.images.first)[index].ptr;
    return CALL(Sprite_DrawBlendedRotated, screen, image, self->x, self->y, self->effect.time,
                scale, scale, alpha);
}
