#include "../types/image_list.h"

/* one entry of an image list's name array: the file and where the picture sits */
typedef struct PictureEntry {
    char *name;         /* 0x00 */
    int32_t offset;     /* 0x04  page * 1000 + line, taken off the zone position */
} PictureEntry;

/* the pile view on the table screen: the card back it draws and the count over it */
typedef struct PileView {
    uint8_t unknown_00[0x18];
    uint32_t blinks;        /* 0x18  the card back blinks only while this is 1 */
    int32_t blink_time;     /* 0x1c  counts up, blinks in bursts of 16 while below 0x80 */
    uint8_t unknown_20[4];
    uint16_t spot;          /* 0x24  bit 0 the player, bits 1 to 5 the place */
    uint8_t unknown_26[0x8a];
    uint32_t glyph_picture; /* 0xb0  the digit's picture, for the NumberFont at 0xac */
    uint32_t glyph_columns; /* 0xb4 */
    uint32_t count;         /* 0xb8  the number drawn over the pile */
} PileView;

/* redraws the pile's card back at its zone and the number of cards left in it */
GAME_FN(0x43d670, THISCALL, uint32_t, BanishedPile_Draw, (PileView *pile, uint32_t arg)) {
    uint32_t spot = pile->spot;
    uint32_t index, rem, x, y;

    uint64_t pos = CALL64(Place_GetZonePos, spot & 1u, (spot >> 1) & 0x1fu, 0u);
    x = (uint32_t)pos;
    y = (uint32_t)(pos >> 32);

    if (pile->count == 0u)
        return 0;

    /* 3 for the pile of the player on this screen, 5 for the other one's */
    uint32_t sel = ((~(uint32_t)Duel_Seats) & 1u) ^ ((~spot) & 1u);
    index = 3u + sel * 2u;

    int blinking = pile->blinks == 1u && pile->blink_time < 0x80 && (pile->blink_time / 16 & 1) != 0;
    if (blinking || (Cursor_CardObject == (uint32_t)(uintptr_t)pile && CardView_HoverGlow != 0u))
        index++;

    Layout *pictures = Pile_Pictures;
    PictureEntry *entries = (PictureEntry *)pictures->list.names;
    int32_t offset = entries[index].offset;
    int32_t pages = offset / 1000;

    uint32_t drawer = (uint32_t)pictures->list.ref.obj;
    rem = (uint32_t)(offset % 1000);
    VCALL(drawer, 0, &index);
    VCALL(pictures, 8, index, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), index * 4u) = 0u;

    uint32_t target = arg;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, target, 0), 0x4c), target,
              FIELD(uint32_t, FIELD(uint32_t, pictures, 0x60), index * 8u + 4u),
              x - (uint32_t)pages, y - rem, 0u, 0u, 0u);

    pictures = NumberFont_Pictures;
    arg = 0;                    /* reused as the glyph index picked for the count */
    drawer = (uint32_t)pictures->list.ref.obj;
    VCALL(drawer, 0, &arg);
    VCALL(pictures, 8, arg, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), arg * 4u) = 0u;
    pile->glyph_picture = FIELD(uint32_t, FIELD(uint32_t, pictures, 0x60), arg * 8u + 4u);

    PictureEntry *font_entries = (PictureEntry *)NumberFont_Pictures->list.names;
    uint32_t columns = (uint32_t)font_entries[0].offset;
    pile->glyph_columns = columns;
    if (columns == 0u)
        columns = 10;
    pile->glyph_columns = columns;

    return CALL(NumberFont_DrawCentered, (uint8_t *)pile + 0xac, target, x, y - 1u,
                pile->count, 0u, 7u);
}
