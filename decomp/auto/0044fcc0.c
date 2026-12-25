#include "../pictures.h"
#include "../types/screen_effect.h"

/* builds the special summon animation and draws the card's picture onto its canvas */
GAME_FN(0x44fcc0, THISCALL, uint32_t, SpSummonEffect_Construct, (SpSummonEffect *self, uint32_t card, uint16_t *spot))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t path[4] = {0, 0, 0, 0};

    CALL(ScreenObject_Construct, self, 1);
    self->effect.time = 0;

    CALL(CardArt_ConstructBase, &self->art);
    self->art.card = -1;
    self->art.field_turned[0].obj = NULL;
    self->art.field_turned[0].vtbl = ADDR(CardPictureRef_Vtable);
    self->art.field_turned[0].prev = NULL;
    self->art.field_turned[0].next = NULL;
    CALL(SharedRef_InitCardPicture, &self->art.field_turned[1], 0, 0);
    CALL(SharedRef_InitCardPicture, &self->art.field_turned[2], 0, 0);
    CALL(SharedRef_InitCardPicture, &self->art.hand, 0, 0);
    CALL(SharedRef_InitCardPicture, &self->art.hand_turned, 0, 0);

    CALL(ImageList_ConstructBase, &self->pictures.list);
    CALL(Vector_ConstructWithAlloc, &self->pictures.list.images, frame + 0x13);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    self->pictures.list.has_load_options = 0;
    self->pictures.list.load_option_c = 0;
    self->pictures.list.load_option_b = 0;
    self->pictures.list.load_option_a = 0;
    self->pictures.name.alloc = (uint8_t)(uintptr_t)spot;
    CALL(String_Tidy, &self->pictures.name, 0);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);

    CALL(Surface_Construct, &self->canvas);
    self->effect.vtbl = ADDR(SpSummonEffect_Vtable);
    self->effect.layer = 0x110;

    uint16_t word = *spot;
    uint64_t pos = CALL64(Place_GetScreenPos, word & 1, (word >> 1) & 0x1f, (word >> 6) & 0xff);
    self->x = (uint32_t)pos;
    self->y = (uint32_t)(pos >> 32);
    self->spot = word;
    self->card = (word & 0x8000) ? card : 0;

    uint32_t file = CALL(String_Construct, frame + 0x38, STR(0x5ebcf8, "duel/effect/sp_summon.txt"), frame + 0x5c);
    uint32_t base = CALL(String_Construct, frame + 0x28, STR(0x5eb5e0, "Mege/y/"), frame + 0x58);
    CALL(String_Concat, path, base, file);
    VCALL(&self->pictures, 0x00, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, frame + 0x28, 1);
    char *text = FIELD(char *, frame, 0x3c);
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }

    /* loads the four pictures of this side */
    int32_t *i = (int32_t *)(frame + 0x5c);
    for (*i = 0; *i < 4; ++*i) {
        VCALL(&self->pictures, 0x08, *i + ((self->spot >> 14) & 1) * 4, 0xffffffff);
    }

    CALL(CardArt_SetCard, &self->art, self->card);

    uint8_t seats = Duel_Seats;
    uint32_t turns = ((self->spot >> 14) & 1) + (((~seats & 1) ^ (~self->spot & 1)) * 2);
    uint32_t picture = CALL(CardArt_GetFieldPicture, &self->art, turns * 90);
    uint32_t *width = (uint32_t *)(frame + 0x1c);
    uint32_t *height = (uint32_t *)(frame + 0x18);
    VCALL(picture, SURFACE_GET_SIZE, width, height);

    VCALL(&self->canvas, SURFACE_CREATE_CLEARED, *width, *height, 0);
    CALL(Surface_BlitConvert, &self->canvas, picture, 0, 0, 0, 0, 0);
    VCALL(&self->canvas, SURFACE_ADD_MIX, picture, 0, 0, 0x40, 0, 0, 0);

    CALL(Sound_Play, 0x1000000e, 0);

    return (uint32_t)self;
}
