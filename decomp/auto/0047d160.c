#include "../types/card_album.h"
#include "../pictures.h"

/* Updates the album card picture with the selected card's full art. */
GAME_FN(0x47d160, THISCALL, uint32_t, AlbumCardInfo_Scroll, (AlbumCardInfo *self)) {
    CALL(CardInfo_Scroll, self);

    if (self->info.shown_card == self->info.card)
        return self->info.shown_card;

    ImageList *pictures = &self->pictures.list;
    uint32_t *slot_a = (uint32_t *)((uint8_t *)guest_frame() + 0x4);
    uint32_t *slot_b = (uint32_t *)((uint8_t *)guest_frame() + 0x8);

    void *lookup = pictures->ref.obj;
    *slot_a = 0;
    VCALL(lookup, 0, slot_a);

    uint32_t index = *slot_a;
    VCALL(pictures, 8, index, 0xffffffffu);

    int32_t *ages = FIELD(int32_t *, pictures, 0x28);
    index = *slot_a;
    ages[index] = 0;

    Surface *picture = ((OwnedPtr *)pictures->images.first)[*slot_a].ptr;
    picture->keep_pixels = 1;

    ImageList *art_list = &CardArt_FullList->list;
    uint32_t card = self->info.card;
    uint32_t name_entry = pictures->names;
    *slot_a = card;
    void *art_lookup = art_list->ref.obj;
    int32_t position = FIELD(int32_t, name_entry, 4);
    VCALL(art_lookup, 0, slot_a);

    index = *slot_a;
    VCALL(art_list, 8, index, 0xffffffffu);

    ages = FIELD(int32_t *, art_list, 0x28);
    index = *slot_a;
    *slot_b = 0;
    ages[index] = 0;

    Surface *art = ((OwnedPtr *)art_list->images.first)[*slot_a].ptr;

    lookup = pictures->ref.obj;
    VCALL(lookup, 0, slot_b);

    index = *slot_b;
    VCALL(pictures, 8, index, 0xffffffffu);

    ages = FIELD(int32_t *, pictures, 0x28);
    index = *slot_b;
    ages[index] = 0;

    int32_t x = position / 1000;
    int32_t y = position % 1000;
    picture = ((OwnedPtr *)pictures->images.first)[*slot_b].ptr;

    return CALL(Surface_BlitConvert, picture, art, x, y, 0, 0, 0);
}
