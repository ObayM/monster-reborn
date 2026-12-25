#include "../types/screen_effect.h"

/* builds the activate animation: loads its pictures and makes the canvas the card is drawn on */
GAME_FN(0x450260, THISCALL, ActivateEffect *, ActivateEffect_Construct,
        (ActivateEffect *self, uint32_t card, uint16_t *spot_ptr))
{
    /* copied first, the parameter's own slot serves as a string allocator below */
    uint16_t *spot = spot_ptr;
    String file, folder;
    uint32_t path[4];

    CALL(ScreenObject_Construct, self, 1);
    self->effect.time = 0;
    CALL(ImageList_Construct, &self->pictures.list);
    self->pictures.name.alloc = (uint8_t)(uintptr_t)spot_ptr;
    CALL(String_Tidy, &self->pictures.name, 0);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);
    CALL(Surface_Construct, &self->canvas);
    self->effect.vtbl = ADDR(ActivateEffect_Vtable);

    uint16_t word = *spot;
    uint64_t pos = CALL64(Place_GetScreenPos, word & 1, (word >> 1) & 0x1f, (word >> 6) & 0xff);
    self->x = (uint32_t)pos;
    self->y = (uint32_t)(pos >> 32);

    uint32_t layer = 0x120;
    if ((*spot & 0x3e) == 0x16) {
        layer = (((*spot >> 6) & 0xff) << 4) + 0x201;
    }
    self->effect.layer = layer;
    self->is_monster = CALL(Card_IsMonster, card) != 0;

    uint32_t name = CALL(String_Construct, &file, STR(0x5ebd14, "duel/effect/activate.txt"), &spot_ptr);
    uint32_t base = CALL(String_Construct, &folder, STR(0x5eb5e0, "Mege/y/"), &card);
    CALL(String_Concat, path, base, name);
    VCALL(&self->pictures, 0x00, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &folder, 1);
    CALL(String_Tidy, &file, 1);

    int32_t width, height;
    if ((*spot & 0x3e) == 0x16) {
        width = CardArt_FullWidth / 2;
        height = CardArt_FullHeight / 2;
    } else if (!(*spot & 0x4000)) {
        width = CardArt_MiniWidth;
        height = CardArt_MiniHeight;
    } else {
        width = CardArt_MiniHeight;
        height = CardArt_MiniWidth;
    }
    VCALL(&self->canvas, SURFACE_CREATE_CLEARED, width, height, 0);
    self->canvas.keep_pixels = 1;
    CALL(Surface_SetFillColor, &self->canvas, 0xffffff);
    CALL(Surface_FillRect, &self->canvas, 0);

    return self;
}
