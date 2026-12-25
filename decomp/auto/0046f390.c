#include "../types/asset_list.h"
#include "../types/deck_card_info.h"
#include "../pictures.h"

/* v / 2 */
static int32_t Half(int32_t v)
{
    return (v - (v >> 31)) >> 1;
}

/* has the list load picture number *slot and returns it. loader is list->ref.obj, it may change the number */
static Surface *LoadPicture(ImageList *list, void *loader, uint32_t *slot)
{
    VCALL(loader, ASSETLIST_LOAD_FROM_FILE, slot);
    uint32_t number = *slot;
    VCALL(list, ASSETLIST_USE, number, 0xffffffff);
    ((int32_t *)((AssetList *)list)->age.data)[*slot] = 0;
    return (Surface *)((OwnedPtr *)list->images.first)[*slot].ptr;
}

/* The card picture, turning over when the card changes. */
GAME_FN(0x46f390, THISCALL, void, DeckCardInfo_DrawCard, (DeckCardInfo *self, Surface *dst)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot = (uint32_t *)(frame + 0x10);
    int32_t *turned_size = (int32_t *)(frame + 0x10);   /* width and height, shares the first word with slot */
    int32_t *width = (int32_t *)(frame + 0x18);
    int32_t *height = (int32_t *)(frame + 0x1c);
    uint32_t *card = (uint32_t *)(frame + 0x24);

    int32_t state = self->turn_state;
    if (state == 1) {
        int32_t time = self->turn_time + 0x10;
        self->turn_time = time;
        if (time >= 0x100)
            time = 0x100;
        self->turn_time = time;
        if (time > 0x80) {
            int32_t previous = self->previous_card;
            if (previous > 0 && previous != self->info.card) {
                Layout *cards = CardArt_FullList;
                VCALL(cards, ASSETLIST_UNLOAD, previous);
            }
            self->previous_card = self->info.card;
        }
        if (self->turn_time == 0x100)
            self->turn_state = 2;
    } else if (state == 3) {
        int32_t time = self->turn_time - 0x10;
        self->turn_time = time;
        if (time <= 0)
            time = 0;
        self->turn_time = time;
        if (time < 0x80) {
            int32_t previous = self->previous_card;
            if (previous > 0 && previous != self->info.card) {
                Layout *cards = CardArt_FullList;
                VCALL(cards, ASSETLIST_UNLOAD, previous);
            }
            self->previous_card = self->info.card;
        }
        if (self->turn_time == 0)
            self->turn_state = 4;
    }

    ImageList *cards = &CardArt_FullList->list;
    *slot = self->previous_card;
    Surface *picture = LoadPicture(cards, cards->ref.obj, slot);
    VCALL(picture, SURFACE_GET_SIZE, width, height);

    int32_t time = self->turn_time;
    if (time == -1) {
        VCALL(dst, SURFACE_DRAW, &self->picture, 0, 0, 0, 0, 0);
        return;
    }

    if (time == 0 || time == 0x100) {
        /* the turn is over: lay the back and the card onto the panel's own picture */
        void *loader = self->pictures.list.ref.obj;
        *slot = 0;
        Surface *back = LoadPicture(&self->pictures.list, loader, slot);
        CALL(Surface_BlitConvert, &self->picture, back, 0, 0, 0, 0, 0);

        cards = &CardArt_FullList->list;
        *slot = self->previous_card;
        Surface *face = LoadPicture(cards, cards->ref.obj, slot);
        CALL(Surface_BlitConvert, &self->picture, face, 7, 0x59, 0, 0, 0);

        VCALL(dst, SURFACE_DRAW, &self->picture, 0, 0, 0, 0, 0);
        self->turn_time = -1;
        return;
    }

    /* mid-turn: the back of a card first, then the card turned by the angle the turn time gives */
    void *loader = self->pictures.list.ref.obj;
    *slot = 0;
    Surface *back = LoadPicture(&self->pictures.list, loader, slot);
    VCALL(dst, SURFACE_DRAW, back, 0, 0, 0, 0, 0);

    int32_t angle = self->turn_time;
    cards = &CardArt_FullList->list;
    int32_t scale;

    if (angle >= 0x80) {
        *card = self->previous_card;
        scale = FIELD(int32_t, Math_Cosines, ((angle - 0x100) & 0x1ff) * 4);
        turned_size[1] = *height;
        turned_size[0] = (scale * *width) >> 16;
    } else {
        int32_t shown = self->previous_card;
        scale = FIELD(int32_t, Math_Cosines, (-angle & 0x1ff) * 4);
        turned_size[1] = *height;
        turned_size[0] = (scale * *width) >> 16;
        *card = shown;
    }

    Surface *turned = LoadPicture(cards, cards->ref.obj, card);

    int32_t turned_width = turned_size[0];
    int32_t x = Half(*width) - Half(turned_width) + 7;
    uint32_t fade = (scale * 207) >> 16;
    fade = (fade & 0xffffff00) | ((fade + 0x30) & 0xff);

    VCALL(dst, 0x18, turned, x, 0x59, fade, 0, turned_size, 0);
}
