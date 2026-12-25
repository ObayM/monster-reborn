#include "../types/asset_list.h"
#include "../types/label.h"
#include "../pictures.h"

/* this function's stack frame. The second word is a height for the centered label, the picture number otherwise */
typedef struct DrawFrame {
    uint8_t unknown_00[0x10];
    uint32_t number;            /* 0x10  the picture, or the surface's height */
    int32_t width;              /* 0x14 */
    int32_t left;               /* 0x18  the cell of the strip */
    int32_t top;                /* 0x1c */
    int32_t right;              /* 0x20 */
    int32_t bottom;             /* 0x24 */
} DrawFrame;

static uint32_t half_signed(uint32_t v) {
    uint32_t t = v + (v >> 31);
    return (t >> 1) | (t & 0x80000000u);
}

/* Draws the label on the target: a cell of a picture strip from the shared pictures, or its own surface,
 * moved over by half its size when asked. */
GAME_FN(0x46f9b0, THISCALL, uint32_t, Label_Draw, (Label *self, uint32_t target)) {
    DrawFrame *frame = (DrawFrame *)guest_frame();

    if (self->draws_cell != 0) {
        uint32_t cell = self->held * self->held_step + self->shown;
        if (cell == 0xffffffff)
            cell = 10;

        uint32_t cell_width = self->cell_width;
        uint32_t next = cell + 1;
        uint32_t pictures = Label_Pictures;
        frame->top = 0;
        frame->left = cell_width * cell;
        frame->right = cell_width * next;
        frame->bottom = self->cell_height;

        uint8_t opaque = self->opaque;
        frame->number = self->picture;

        VCALL(FIELD(uint32_t, pictures, 0x50), 0, &frame->number);
        uint32_t picture = frame->number;
        VCALL(pictures, ASSETLIST_USE, picture, 0xffffffff);
        uint32_t used = frame->number;
        uint32_t ages = FIELD(uint32_t, pictures, 0x28);
        FIELD(uint32_t, ages + used * 4, 0) = 0;

        uint32_t vtbl = FIELD(uint32_t, target, 0);
        uint32_t x = self->x;
        uint32_t y = self->y;
        uint32_t shown = frame->number;
        uint32_t images = FIELD(uint32_t, pictures, 0x60);
        uint32_t strip = FIELD(uint32_t, images + shown * 8 + 4, 0);
        return CALL_THIS(FIELD(uint32_t, vtbl + (opaque != 0 ? SURFACE_DRAW : SURFACE_COPY_KEYED), 0), target,
                         strip, x, y, &frame->left, 0, 0);
    }

    if (self->centered != 0) {
        Surface *surface = &self->surface;
        VCALL(surface, SURFACE_GET_SIZE, &frame->width, &frame->number);

        uint8_t opaque = self->opaque;
        uint32_t vtbl = FIELD(uint32_t, target, 0);
        uint32_t width = frame->width;
        uint32_t height = frame->number;
        uint32_t x = self->offset_x + self->x + half_signed(width);
        uint32_t y = self->offset_y + self->y + half_signed(height);
        return CALL_THIS(FIELD(uint32_t, vtbl + (opaque != 0 ? SURFACE_DRAW : SURFACE_COPY_KEYED), 0), target,
                         surface, x, y, 0, &self->scale_x, 0);
    }

    uint32_t vtbl = FIELD(uint32_t, target, 0);
    uint32_t draw = FIELD(uint32_t, vtbl + (self->opaque != 0 ? SURFACE_DRAW : SURFACE_COPY_KEYED), 0);
    return CALL_THIS(draw, target, &self->surface, self->x, self->y, 0, 0, 0);
}
