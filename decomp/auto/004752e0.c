#include "../types/asset_list.h"
#include "../types/deck_windows.h"

/* redraws one page of the warning window's text, clipped and shifted by its scroll bar */
GAME_FN(0x4752e0, THISCALL, uint32_t, WarningWindow_DrawContents, (WarningWindow *self, uint8_t *target)) {
    uint32_t page;
    uint32_t rect[4];
    void *ref_obj;
    Layout *pictures;
    uint32_t *page_flags;
    uint32_t *images;
    TextLayoutRef *layout_ref;
    uint8_t *metrics;
    ScrollBar *scroll;
    uint32_t value;
    uint32_t old_bottom;
    uint32_t limit;
    int32_t whole;
    int32_t part;
    int32_t remainder;
    uint32_t layout;

    ref_obj = self->panel.pictures.list.ref.obj;
    page = self->panel.page;
    pictures = &self->panel.pictures;
    VCALL(ref_obj, 0, &page);
    VCALL(pictures, ASSETLIST_USE, page, 0xffffffff);

    page_flags = FIELD(uint32_t *, pictures, 0x28);
    page_flags[page] = 0;
    images = (uint32_t *)self->panel.pictures.list.images.first;
    VCALL(target, SURFACE_DRAW, FIELD(uint32_t, images, page * 8 + 4), 0, 0, 0, 0, 0);

    layout_ref = &self->text_layout;
    metrics = (uint8_t *)VCALL(layout_ref, 8);
    metrics += 0x18;               /* its rectangle */
    rect[0] = FIELD(uint32_t, metrics, 0);
    rect[1] = FIELD(uint32_t, metrics, 4);
    rect[2] = FIELD(uint32_t, metrics, 8);
    rect[3] = FIELD(uint32_t, metrics, 0xc);

    scroll = &self->scroll;
    value = VCALL(scroll, 0x2c);

    old_bottom = rect[3];
    rect[1] = value;
    limit = value + 0x61;
    if ((int32_t)old_bottom >= (int32_t)limit) {
        rect[3] = limit;
    }

    /* the place of the text, x*1000+y in the layout file */
    whole = ((AssetEntry *)self->panel.pictures.list.names)->priority;
    part = whole / 1000;
    remainder = whole % 1000;

    uint32_t vtbl = FIELD(uint32_t, target, 0);   /* read before the layout is asked for */
    layout = VCALL(layout_ref, 8);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x4c), target, layout, (uint32_t)part, (uint32_t)remainder, rect, 0, 0);

    return VCALL(scroll, CONTROL_DRAW, target);
}
