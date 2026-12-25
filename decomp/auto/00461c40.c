#include "../types/panel.h"
#include "../pictures.h"

/* the size, offset and transparency a panel is drawn with while it opens, switches pages or closes */
static int32_t shift_right(int32_t value, unsigned count) {
    count &= 31u;
    if (value < 0)
        return (int32_t)~((~(uint32_t)value) >> count);
    return (int32_t)((uint32_t)value >> count);
}

static int32_t divide_by_10(uint32_t value) {
    return ((int32_t)value) / 10;
}

GAME_FN(0x461c40, THISCALL, void, Panel_GetOpeningRect,
    (Panel *self, int32_t *out_offset, int32_t *out_rect, int32_t *out_size, int32_t *out_alpha)) {
    /* out slots in the original's own frame, the calls below write their results there */
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *page_slot = (int32_t *)(frame + 0x10);
    int32_t *width_slot = (int32_t *)(frame + 0x14);
    int32_t *height_slot = (int32_t *)(frame + 0x18);

    if (self->state == PANEL_HIDDEN)
        return;

    *(volatile int32_t *)page_slot = self->page;

    void *ref_object = self->pictures.list.ref.obj;
    uint32_t *vtable = (uint32_t *)*(uint32_t *)ref_object;
    CALL_THIS(vtable[0], ref_object, page_slot);

    {
        int32_t page = *(volatile int32_t *)page_slot;
        uint8_t *pictures_base = (uint8_t *)&self->pictures;
        uint32_t *pictures_vtable = (uint32_t *)*(uint32_t *)pictures_base;
        CALL_THIS(pictures_vtable[2], pictures_base, (uint32_t)page, 0xffffffffu);
    }

    {
        uint32_t index = (uint32_t)*(volatile int32_t *)page_slot;
        uint32_t *page_flags = FIELD(uint32_t *, self, 0x38);
        page_flags[index] = 0;
    }

    {
        uint32_t index = (uint32_t)*(volatile int32_t *)page_slot;
        uint8_t *picture_list = self->pictures.list.images.first;
        uint8_t *picture = (uint8_t *)*(uint32_t *)(picture_list + index * 8u + 4u);
        uint32_t *picture_vtable = (uint32_t *)*(uint32_t *)picture;
        CALL_THIS(picture_vtable[14], picture, width_slot, height_slot);
    }

    int32_t width = *(volatile int32_t *)width_slot;
    int32_t height = *(volatile int32_t *)height_slot;

    out_rect[1] = 0;
    out_rect[0] = 0;
    out_rect[2] = width;
    out_rect[3] = height;

    int32_t state = self->state;
    uint32_t cosine_index;
    if (state == PANEL_OPENING) {
        int32_t progress = self->progress;
        if (progress >= 0x80)
            progress = 0x80;
        cosine_index = ((uint32_t)progress - 0x80u) & 0x1ffu;
    } else if (state == PANEL_SWITCHING) {
        int32_t progress = self->progress;
        uint32_t shifted = (uint32_t)progress + 0x80u;
        int32_t clamped = (int32_t)shifted;
        if (clamped >= 0x100)
            clamped = 0x100;
        cosine_index = ((uint32_t)clamped - 0x80u) & 0x1ffu;
    } else if (state == PANEL_CLOSING) {
        int32_t progress = self->progress;
        if (progress >= 0x80)
            progress = 0x80;
        cosine_index = (0u - (uint32_t)progress) & 0x1ffu;
    } else {
        return;
    }

    int32_t cosine = Math_Cosines[cosine_index];
    int32_t inverse = (int32_t)(0x10000u - (uint32_t)cosine);

    if (state == PANEL_SWITCHING) {
        int32_t wide = divide_by_10((uint32_t)inverse * (uint32_t)width * 2u);
        out_size[0] = (int32_t)((uint32_t)width - (uint32_t)shift_right(wide, 16));
        int32_t tall = divide_by_10((uint32_t)inverse * (uint32_t)height * 2u);
        out_size[1] = (int32_t)((uint32_t)height - (uint32_t)shift_right(tall, 16));
        out_alpha[0] = shift_right((int32_t)(0x100u - (uint32_t)inverse), 8);
        out_offset[0] = shift_right(wide, 17);
        out_offset[1] = shift_right(tall, 17);
        return;
    }

    int32_t wide = divide_by_10((uint32_t)inverse * (uint32_t)width * 2u);
    out_size[0] = (int32_t)((uint32_t)width + (uint32_t)shift_right(wide, 16));
    int32_t tall = divide_by_10((uint32_t)inverse * (uint32_t)height * 2u);
    out_size[1] = (int32_t)((uint32_t)height + (uint32_t)shift_right(tall, 16));

    int32_t masked = (int32_t)((uint32_t)cosine & 0xffffff00u);
    if (masked < 0xff00)
        cosine = shift_right(cosine, 8);
    else
        cosine = 0xff;

    out_alpha[0] = cosine;
    out_offset[0] = (int32_t)(0u - (uint32_t)shift_right(wide, 17));
    out_offset[1] = (int32_t)(0u - (uint32_t)shift_right(tall, 17));
}
