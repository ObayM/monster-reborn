#include "../pictures.h"
#include "../types/screen_effect.h"

/* arithmetic shift right, written out on the unsigned value */
static int32_t Sar32(int32_t value, unsigned count)
{
    if (value < 0)
        return ~(~(uint32_t)value >> count);
    return (uint32_t)value >> count;
}

/* the picture the layout's picker chooses for the slot, loaded and marked as just used */
static uint32_t Picture_Pick(ImageList *list, uint32_t *slot)
{
    void *picker = list->ref.obj;
    VCALL(picker, 0, slot);
    uint32_t index = *slot;
    VCALL(list, 8, index, -1);
    FIELD(uint32_t *, list, 0x28)[index] = 0;
    return (uint32_t)((OwnedPtr *)list->images.first)[index].ptr;
}

/* draws the two card pictures with the activation canvas between them */
GAME_FN(0x4505d0, THISCALL, uint32_t, ActivateEffect_Draw, (ActivateEffect *self, uint32_t screen))
{
    int32_t height, width;
    uint32_t slot;
    VCALL(&self->canvas, SURFACE_GET_SIZE, &width, &height);

    int32_t scale = Math_Cosines[(self->effect.time - 0x80) & 0x1ff];
    int32_t alpha = (int32_t)(scale & 0xffffff00) < 0x10000 ? Sar32(scale, 8) : 0xff;

    ImageList *list = &self->pictures.list;
    slot = self->is_monster * 2 + 1;
    uint32_t picture = Picture_Pick(list, &slot);
    CALL(Sprite_DrawBlendedRotated, screen, picture, self->x, self->y, self->effect.time / 2, scale, scale, alpha);

    int32_t y = self->y - height / 2;
    int32_t x = self->x - width / 2;
    VCALL(screen, SURFACE_DRAW_FADED, &self->canvas, x, y, Sar32(scale, 9), 0, 0, 0);

    slot = self->is_monster * 2;
    picture = Picture_Pick(list, &slot);
    return CALL(Sprite_DrawBlendedRotated, screen, picture, self->x, self->y, self->effect.time, scale, scale, alpha);
}
