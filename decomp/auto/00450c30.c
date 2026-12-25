#include "../types/card_view.h"
#include "../types/screen_object.h"

/* the break effect over a card: a screen object with the card's art and a picture set loaded from a layout file */
typedef struct BreakEffect {
    ScreenObject object;        /* 0x00 */
    uint32_t unknown_10;        /* 0x10 */
    int32_t x;                  /* 0x14 */
    int32_t y;                  /* 0x18 */
    CardSpot spot;              /* 0x1c */
    Layout layout;              /* 0x20 */
    CardArt art;                /* 0xac */
} BreakEffect;
_Static_assert(offsetof(BreakEffect, layout) == 0x20, "BreakEffect.layout");
_Static_assert(offsetof(BreakEffect, art) == 0xac, "BreakEffect.art");

/* builds the break effect over a card, loads its picture set and plays the sound */
GAME_FN(0x450c30, THISCALL, uint32_t, BreakEffect_Construct, (BreakEffect *self, uint32_t card, const CardSpot *spot_ptr))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    Layout *layout;
    CardArt *art;
    uint32_t layer, spot_word, path, prefix, text, card_art, vtbl, fn;
    uint64_t pos;
    uint32_t joined[4];

    CALL(ScreenObject_Construct, self, 1);
    layout = &self->layout;
    self->unknown_10 = 0;
    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    /* the original stamps the low byte of the spot pointer into the allocator byte before tidying */
    layout->name.alloc = (uint8_t)(uintptr_t)spot_ptr;
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);

    art = &self->art;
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

    self->object.vtbl = ADDR(BreakEffect_Vtable);

    /* place 0xb layers its cards by index, every other place shares one layer */
    spot_word = spot_ptr->word;
    if ((spot_word & 0x3e) == 0x16)
        layer = ((spot_word >> 6) & 0xff) * 0x10 + 0x201;
    else
        layer = 0x110;
    self->object.layer = layer;

    spot_word = spot_ptr->word;
    pos = CALL64(Place_GetScreenPos, spot_word & 1, (spot_word >> 1) & 0x1f, (spot_word >> 6) & 0xff);
    self->x = (uint32_t)pos;
    self->y = (uint32_t)(pos >> 32);

    spot_word = spot_ptr->word;
    self->spot.word = (uint16_t)spot_word;

    /* the file name and the directory are built in String locals of the original stack frame */
    path = CALL(String_Construct, frame + 0x30, STR(0x5ebd30, "duel/effect/break.txt"), frame + 0x54);
    *(uint32_t *)(frame + 0x14) = path;
    prefix = CALL(String_Construct, frame + 0x20, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);

    CALL(String_Concat, joined, prefix, path);
    vtbl = layout->list.vtbl;
    fn = *(uint32_t *)vtbl;
    CALL_THIS(fn, layout, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, frame + 0x20, 1);

    /* lets go of the file name's text */
    text = *(uint32_t *)(frame + 0x34);
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
    }

    spot_word = spot_ptr->word;
    card_art = (spot_word & 0x8000) ? card : 0;
    CALL(CardArt_SetCard, art, card_art);
    CALL(Sound_Play, 0x10000008, 0);
    return (uint32_t)self;
}
