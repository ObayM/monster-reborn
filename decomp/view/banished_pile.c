/* The banished pile */
#include "../types/asset_list.h"
#include "../types/card_view.h"
#include "../pictures.h"

/* constructor: the first pile created also sets up the shared pile pictures and loads their layout */
GAME_FN(0x43d090, THISCALL, uint32_t *, BanishedPile_Construct, (Pile *self)) {
    String path;
    String prefix;
    uint32_t combined[4];

    CALL(CardView_Construct, self, 0);
    self->count = 0;
    self->vtbl = ADDR(Pile_Vtable);
    self->layer = 0x100;
    self->active = 0;

    if (Pile_PictureRefs++ == 0) {
        uint8_t *empty1 = (uint8_t *)guest_frame() + 0x12;
        uint8_t *empty2 = (uint8_t *)guest_frame() + 0x13;
        uint8_t emptyByte = ORIG_STACK(uint8_t, 0x12);
        uint32_t path_text, prefix_text;

        Layout *pictures = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (pictures != NULL) {
            CALL(ImageList_ConstructBase, pictures);
            CALL(Vector_Construct, &pictures->list.images);
            pictures->list.vtbl = ADDR(ImageList_Vtable);
            pictures->list.has_load_options = 0;
            pictures->list.load_option_c = 0;
            pictures->list.load_option_b = 0;
            pictures->list.load_option_a = 0;
            pictures->name.alloc = emptyByte;
            CALL(String_Tidy, &pictures->name, 0);
            pictures->list.vtbl = ADDR(Layout_Vtable);
        }
        Pile_Pictures = pictures;

        path_text = CALL(String_Construct, &path, (const char *)STR(0x5eba20, "duel/card/deck.txt"), empty1);
        prefix_text = CALL(String_Construct, &prefix, (const char *)STR(0x5eb5e0, "Mege/y/"), empty2);
        CALL(String_Concat, combined, prefix_text, path_text);
        CALL_THIS(((uint32_t *)pictures->list.vtbl)[0], pictures, combined[0], combined[1], combined[2], combined[3]);
        CALL(String_Tidy, &prefix, 1);
        CALL(String_Tidy, &path, 1);
    }

    self->vtbl = ADDR(BanishedPile_Vtable);
    self->layer = 0xff;
    return (uint32_t *)self;
}

GAME_DELETE(0x43d1e0, Pile_Delete, BanishedPile_Destruct)

/* destructor: steps back through Pile, CardView and the number font, releasing each shared global it was the last user of */
GAME_FN(0x43d200, THISCALL, uint32_t, BanishedPile_Destruct, (CardView *self)) {
    self->vtbl = ADDR(Pile_Vtable);
    if (--Pile_PictureRefs == 0) {
        Layout *pictures = Pile_Pictures;
        if (pictures != NULL) {
            VCALL(pictures, IMAGELIST_DELETE, 1);
            Pile_Pictures = NULL;
        }
    }

    self->vtbl = ADDR(CardView_Vtable);
    if (--CardView_Refs == 0) {
        CardArt *back = (CardArt *)CardView_BackPictures;
        if (back != NULL) {
            CALL(CardArt_Destruct, back);
            CALL(Mem_Free, back);
            CardView_BackPictures = 0;
        }

        Layout *icons = CardView_Icons;
        if (icons != NULL) {
            VCALL(icons, IMAGELIST_DELETE, 1);
            CardView_Icons = NULL;
        }
    }

    self->number_vtbl = ADDR(NumberFont_Vtable);
    if (--NumberFont_Users == 0) {
        Layout *pictures = NumberFont_Pictures;
        if (pictures != NULL) {
            VCALL(pictures, IMAGELIST_DELETE, 1);
            NumberFont_Pictures = NULL;
        }
    }

    CALL(CardArt_Destruct, &self->art);
    return CALL(ScreenObject_Destruct, self);
}

GAME_DELETE(0x43d310, BanishedPile_Delete, Pile_Destruct)

/* deletes a shared picture list once its pointer is set, for a count that just reached zero */
static void DeletePictures(Layout **pictures) {
    if (*pictures) {
        VCALL(*pictures, IMAGELIST_DELETE, 1);
        *pictures = NULL;
    }
}

/* lets go of the shared picture lists and the embedded card art, then runs the base destructor */
GAME_FN(0x43d330, THISCALL, uint32_t, Pile_Destruct, (Pile *self)) {
    CardArt *back;

    self->vtbl = ADDR(Pile_Vtable);
    if (--Pile_PictureRefs == 0) {
        DeletePictures(&Pile_Pictures);
    }

    self->vtbl = ADDR(CardView_Vtable);
    if (--CardView_Refs == 0) {
        back = (CardArt *)CardView_BackPictures;
        if (back != 0) {
            CALL(CardArt_Destruct, back);
            CALL(Mem_Free, back);
            CardView_BackPictures = 0;
        }
        DeletePictures(&CardView_Icons);
    }

    self->number_vtbl = ADDR(NumberFont_Vtable);
    if (--NumberFont_Users == 0) {
        DeletePictures(&NumberFont_Pictures);
    }

    CALL(CardArt_Destruct, &FIELD(CardArt, self, 0x54));
    return CALL(ScreenObject_Destruct, self);
}

/* adds the card to the banished pile and starts the banishing animation for it */
GAME_FN(0x43d440, THISCALL, uint32_t, BanishedPile_PushCard, (Pile *self, uint32_t card, uint32_t unknown)) {
    CALL(Pile_AddCard, self, card, unknown);
    uint32_t effect = CALL(Mem_Alloc, 0xac);
    *(uint32_t *)((uint8_t *)guest_frame() + 0x1c) = effect;
    uint32_t overlay = 0;
    if (effect != 0) {
        uint16_t *spot_out = (uint16_t *)((uint8_t *)guest_frame() + 0x20);
        uint32_t spot = CALL(CardView_GetSpot, self, spot_out);
        overlay = CALL(BanishEffect_Construct, effect, card, spot);
    }
    uint32_t result = CALL(DuelField_AddOverlay, overlay);
    self->mode = 1;
    self->timer = 0x100;
    return result;
}

static void *BanishedPile_Picture(Layout *pictures, uint32_t number, uint32_t *slot)
{
    void *shared = pictures->list.ref.obj;
    uint32_t *table = FIELD(uint32_t *, shared, 0);
    *slot = number;
    CALL_THIS(table[0], shared, slot);
    uint32_t index = *slot;
    VCALL(pictures, 0x08, index, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[index] = 0;
    return ((OwnedPtr *)pictures->list.images.first)[index].ptr;
}

/* is the point on an opaque pixel of the banished pile's picture? */
GAME_FN(0x43d4d0, THISCALL, uint32_t, BanishedPile_PointAt, (Pile *self, uint32_t x, uint32_t y)) {
    int32_t width = 0;
    int32_t height = 0;
    uint32_t slot;
    if (self->count == 0) {
        return 0;
    }

    uint16_t spot = self->spot;
    uint64_t middle = CALL64(Place_GetZonePos, spot & 1, (spot >> 1) & 0x1f, 0);
    uint32_t middle_x = (uint32_t)middle;
    uint32_t middle_y = (uint32_t)(middle >> 32);
    uint32_t number = (((~Duel_Seats) & 1 ^ (~self->spot & 1)) + 1) * 3;

    Layout *pictures = Pile_Pictures;
    /* the size is stored as width * 1000 + height, 0 means ask the picture */
    int32_t size = FIELD(int32_t, pictures->list.names, number * 8 + 4);
    if (size == 0) {
        void *picture = BanishedPile_Picture(pictures, number, &slot);
        VCALL(picture, SURFACE_GET_SIZE, &width, &height);
        pictures = Pile_Pictures;
        width /= 2;
        height /= 2;
    } else {
        width = size / 1000;
        height = size % 1000;
    }

    uint32_t picture_x = x + (width - middle_x);
    uint32_t picture_y = y + (height - middle_y);
    void *picture = BanishedPile_Picture(pictures, number, &slot);
    return VCALL(picture, SURFACE_GET_PIXEL_OPACITY, picture_x, picture_y) != 0;
}

/* counts down, by 8 in mode 1 and by 1 in mode 9, then stops */
GAME_FN(0x43d630, THISCALL, void, BanishedPile_Update, (uint8_t *self))
{
    int32_t mode = FIELD(int32_t, self, 0x18);
    int32_t *counter = &FIELD(int32_t, self, 0x1c);

    if (mode == 1 && (*counter -= 8))
        return;
    if (mode == 9 && --*counter > 0)
        return;
    FIELD(uint32_t, self, 0x18) = 0;
    *counter = 0;
}

/* one entry of an image list's name array: the file and where the picture sits */
typedef struct {
    char *name;         /* 0x00 */
    int32_t offset;     /* 0x04  page * 1000 + line, taken off the zone position */
} PictureEntry;

/* redraws the pile's card back at its zone and the number of cards left in it */
GAME_FN(0x43d670, THISCALL, uint32_t, BanishedPile_Draw, (Pile *pile, uint32_t arg)) {
    uint32_t spot = pile->spot;
    uint64_t pos = CALL64(Place_GetZonePos, spot & 1, (spot >> 1) & 0x1f, 0);
    uint32_t x = (uint32_t)pos;
    uint32_t y = (uint32_t)(pos >> 32);

    if (pile->count == 0)
        return 0;

    /* 3 for the pile of the player on this screen, 5 for the other one's */
    int index = 3 + ((~Duel_Seats & 1) ^ (~spot & 1)) * 2;
    int blinking = pile->mode == 1 && pile->timer < 0x80 && (pile->timer / 16 & 1) != 0;
    if (blinking || (Cursor_CardObject == (uint32_t)pile && CardView_HoverGlow != 0))
        index++;

    Layout *pictures = Pile_Pictures;
    PictureEntry *entries = (PictureEntry *)pictures->list.names;
    int32_t offset = entries[index].offset;
    int32_t left = offset / 1000;
    int32_t top = offset % 1000;
    VCALL(pictures->list.ref.obj, 0, &index);
    VCALL(pictures, ASSETLIST_USE, index, 0xffffffff);
    ((int32_t *)((AssetList *)pictures)->age.data)[index] = 0;
    void *back = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
    uint32_t target = arg;
    VCALL(target, 0x4c, back, x - left, y - top, 0, 0, 0);

    pictures = NumberFont_Pictures;
    arg = 0;                    /* reused as the glyph index picked for the count */
    VCALL(pictures->list.ref.obj, 0, &arg);
    VCALL(pictures, ASSETLIST_USE, arg, 0xffffffff);
    ((int32_t *)((AssetList *)pictures)->age.data)[arg] = 0;
    pile->number_digits = (uint32_t)((OwnedPtr *)pictures->list.images.first)[arg].ptr;

    PictureEntry *font_entries = (PictureEntry *)NumberFont_Pictures->list.names;
    uint32_t columns = (uint32_t)font_entries[0].offset;
    pile->number_width = columns;
    if (columns == 0)
        columns = 10;
    pile->number_width = columns;

    return CALL(NumberFont_DrawCentered, &pile->number_vtbl, target, x, y - 1, pile->count, 0, 7);
}
