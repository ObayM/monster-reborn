#include "../types/card_view.h"

/* constructor for a card view: empty picture references, shared number font and icon list, start pose */
GAME_FN(0x4182e0, THISCALL, uint32_t, CardView_Construct, (CardView *self, int32_t card_id)) {
    CALL(ScreenObject_Construct, self, 1);
    CardArt *art = &self->art;
    CALL(CardArt_ConstructBase, art);
    art->card = -1;
    art->field_turned[0].obj = NULL;
    art->field_turned[0].vtbl = ADDR(CardPictureRef_Vtable);
    art->field_turned[0].prev = NULL;
    art->field_turned[0].next = NULL;
    CALL(SharedRef_InitCardPicture, &art->field_turned[1], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->field_turned[2], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->hand, 0, 0);
    CALL(SharedRef_InitCardPicture, &art->hand_turned, 0, 0);

    self->number_vtbl = ADDR(NumberFont_Vtable);
    if (NumberFont_Users++ == 0) {
        Layout *font = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (font != NULL) {
            CALL(ImageList_Construct, font);
            uint8_t alloc_byte = ORIG_STACK(uint8_t, 0xe);
            CALL(Vector_ConstructWithAlloc, &font->name, &alloc_byte);
            font->list.vtbl = ADDR(Layout_Vtable);
        }
        NumberFont_Pictures = font;
        CALL(ImageList_LoadGameFile, font, STR(0x5eb7d4, "duel/font/number.txt"));
    }
    self->number_digits = 0;
    self->number_width = 10;
    self->vtbl = ADDR(CardView_Vtable);

    if (CardView_Refs++ == 0) {
        CardArt *backs = (CardArt *)CALL(Mem_Alloc, sizeof(CardArt));
        if (backs != NULL) {
            CALL(CardArt_ConstructBase, backs);
            backs->card = 0;
            CALL(SharedRef_InitCardPicture, &backs->field_turned[0], 0, 0);
            CALL(SharedRef_InitCardPicture, &backs->field_turned[1], 0, 0);
            CALL(SharedRef_InitCardPicture, &backs->field_turned[2], 0, 0);
            CALL(SharedRef_InitCardPicture, &backs->hand, 0, 0);
            CALL(SharedRef_InitCardPicture, &backs->hand_turned, 0, 0);
        }
        CardView_BackPictures = (uint32_t)backs;

        Layout *icons = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (icons != NULL) {
            CALL(ImageList_ConstructBase, icons);
            CALL(Vector_Construct, &icons->list.images);
            icons->list.vtbl = ADDR(ImageList_Vtable);
            icons->list.has_load_options = 0;
            icons->list.load_option_c = 0;
            icons->list.load_option_b = 0;
            icons->list.load_option_a = 0;
            uint8_t alloc_byte = ORIG_STACK(uint8_t, 0xf);
            CALL(Vector_ConstructWithAlloc, &icons->name, &alloc_byte);
            icons->list.vtbl = ADDR(Layout_Vtable);
        }
        CardView_Icons = icons;
        CALL(ImageList_LoadGameFile, icons, STR(0x5eb870, "duel/card/card.txt"));
    }

    self->x = 0;
    self->y = 0;
    self->visible = 1;
    self->upright = 0;
    self->target_fixed = 0;
    self->move_progress = 0;
    self->effect = 0;
    self->effect_timer = 0;
    self->from_x = 0;
    self->from_y = 0;
    self->angle = 0;
    self->scale = 0x10000;
    self->face = 0;
    CALL(CardView_SetCardId, self, card_id);
    self->layer = 0x100;
    return (uint32_t)self;
}
