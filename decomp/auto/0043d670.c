#include "../types/asset_list.h"
#include "../types/card_pile.h"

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
