#include "../types/asset_list.h"
#include "../types/deck_table.h"
#include "../pictures.h"
#include "../types/trunk_panel.h"

/* a global that is read where it stands, every time */
#define NOW(v) (*(volatile int32_t *)&(v))

/* v / 128 */
static int32_t Div128(int32_t v)
{
    return (v + ((v >> 31) & 0x7f)) >> 7;
}

/* draws one of the list's pictures, the screen's table of functions is read before the picture is asked for */
static void DrawListPicture(TrunkPanel *self, Surface *view, uint32_t number, uint32_t draw, int32_t x, int32_t y)
{
    uint32_t *table = FIELD(uint32_t *, view, 0);
    uint32_t picture = CALL(ImageList_Get, &self->pictures, number);
    CALL_THIS(table[draw / 4], view, picture, x, y, 0, 0, 0);
}

/* how many lines of the list have a card, at most 10 */
static int32_t VisibleLines(TrunkPanel *self)
{
    Vector *cards = &((DeckTable *)self->table)->shown[DECK_ROW_TRUNK];
    if (!cards->first)
        return 0;
    if ((int32_t)((cards->last - cards->first) & 0xfffffff0) > 0xa0)
        return 10;
    return (int32_t)(cards->last - cards->first) >> 4;
}

/* draws the trunk panel: frame and column pictures, the scroll bar, then places the copies and limit labels of each line */
GAME_FN(0x46ddb0, THISCALL, uint32_t, TrunkPanel_Draw, (TrunkPanel *self, Surface *view)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    struct rect *shown = (struct rect *)(frame + 0x10);
    volatile uint32_t *slot = (volatile uint32_t *)(frame + 0x24);

    volatile struct rect *bounds = shown;
    bounds->right = 0xbd - NOW(TrunkPanel_SlideX);
    bounds->left = 0;
    bounds->top = 0;
    bounds->bottom = 600;

    DrawListPicture(self, view, 6, SURFACE_DRAW, 0x247, 0);
    DrawListPicture(self, view, 7, SURFACE_DRAW, 0x247, 0x255);
    uint32_t *table = FIELD(uint32_t *, view, 0);
    int32_t x = NOW(TrunkPanel_SlideX) + 0x2a8;
    CALL_THIS(table[SURFACE_COPY_KEYED / 4], view, &self->surface, x, 0, shown, 0, 0);

    int32_t open = self->open - 0x80;
    int32_t y = Div128((open > 0 ? open : 0) * 39) - 39;
    DrawListPicture(self, view, 2, SURFACE_COPY_KEYED, 0x26c, y);

    *slot = 1;
    VCALL(self->pictures.list.ref.obj, ASSETLIST_LOAD_FROM_FILE, slot);
    uint32_t number = *slot;
    VCALL(&self->pictures, ASSETLIST_USE, number, 0xffffffff);
    number = *slot;
    ((volatile int32_t *)((AssetList *)&self->pictures)->age.data)[number] = 0;
    number = *slot;
    void *picture = ((OwnedPtr *)self->pictures.list.images.first)[number].ptr;
    VCALL(view, SURFACE_COPY_KEYED, picture, 0x2ff, 0, 0, 0, 0);

    VCALL(&self->scroll, CONTROL_DRAW, view);

    uint32_t end = (uint32_t)&self->copies[0].y;    /* returned, just past the last line placed */
    for (int32_t line = 0; line < VisibleLines(self); line++, end += sizeof(Label)) {
        int32_t top = NOW(DeckTable_OriginY);
        int32_t left = NOW(DeckTable_ListOriginX);
        int32_t slide = NOW(TrunkPanel_SlideX);
        NOW(self->copies[line].y) = line * 55 + top + 35;
        NOW(self->copies[line].x) = left + slide + 15;

        top = NOW(DeckTable_OriginY);
        left = NOW(DeckTable_ListOriginX);
        slide = NOW(TrunkPanel_SlideX);
        NOW(self->limits[line].y) = line * 55 + top - 2;
        NOW(self->limits[line].x) = left + slide - 1;
    }
    return end;
}
