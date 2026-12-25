#include "../types/deck_windows.h"

/* redraws one page of the warning window's text, clipped and shifted by its scroll bar */
GAME_FN(0x4752e0, THISCALL, uint32_t, WarningWindow_DrawContents, (WarningWindow *self, uint8_t *arg1)) {
    uint32_t page;
    uint32_t rect[4];
    void *ref_obj;
    Layout *pictures;
    uint8_t *vt;
    uint32_t *page_flags;
    uint32_t *images;
    uint32_t image;
    TextLayoutRef *layout_ref;
    uint8_t *layout_vt;
    uint8_t *metrics;
    ScrollBar *scroll;
    uint8_t *arg1_vt;
    uint32_t value;
    uint32_t old_bottom;
    uint32_t limit;
    uint8_t *names;
    uint32_t packed;
    int32_t whole;
    int32_t part;
    int32_t remainder;
    uint32_t layout_obj;

    ref_obj = self->panel.pictures.list.ref.obj;
    page = self->panel.page;
    pictures = &self->panel.pictures;
    vt = (uint8_t *)FIELD(uint32_t, ref_obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), ref_obj, &page);

    vt = (uint8_t *)FIELD(uint32_t, pictures, 0);
    CALL_THIS(FIELD(uint32_t, vt, 8), pictures, page, 0xffffffff);

    page_flags = FIELD(uint32_t *, self, 0x38);
    page_flags[page] = 0;
    images = (uint32_t *)self->panel.pictures.list.images.first;
    vt = (uint8_t *)FIELD(uint32_t, arg1, 0);
    image = FIELD(uint32_t, images, page * 8 + 4);
    CALL_THIS(FIELD(uint32_t, vt, 0xc), arg1, image, 0, 0, 0, 0, 0);

    layout_ref = &self->text_layout;
    vt = (uint8_t *)FIELD(uint32_t, layout_ref, 0);
    metrics = (uint8_t *)CALL_THIS(FIELD(uint32_t, vt, 8), layout_ref);
    metrics += 0x18;
    rect[0] = FIELD(uint32_t, metrics, 0);
    rect[1] = FIELD(uint32_t, metrics, 4);
    rect[2] = FIELD(uint32_t, metrics, 8);
    rect[3] = FIELD(uint32_t, metrics, 0xc);

    scroll = &self->scroll;
    vt = (uint8_t *)FIELD(uint32_t, scroll, 0);
    value = CALL_THIS(FIELD(uint32_t, vt, 0x2c), scroll);

    old_bottom = rect[3];
    rect[1] = value;
    limit = value + 0x61;
    if ((int32_t)old_bottom >= (int32_t)limit) {
        rect[3] = limit;
    }

    names = (uint8_t *)self->panel.pictures.list.names;
    packed = FIELD(uint32_t, names, 4);
    whole = (int32_t)packed;
    part = whole / 1000;
    remainder = whole % 1000;

    arg1_vt = (uint8_t *)FIELD(uint32_t, arg1, 0);
    layout_vt = (uint8_t *)FIELD(uint32_t, layout_ref, 0);
    layout_obj = CALL_THIS(FIELD(uint32_t, layout_vt, 8), layout_ref);

    CALL_THIS(FIELD(uint32_t, arg1_vt, 0x4c), arg1, layout_obj, (uint32_t)part, (uint32_t)remainder, rect, 0, 0);

    vt = (uint8_t *)FIELD(uint32_t, scroll, 0);
    return CALL_THIS(FIELD(uint32_t, vt, 0x14), scroll, arg1);
}
