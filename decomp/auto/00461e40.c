#include "../types/panel.h"
#include "../types/surface.h"

typedef struct Box {
    uint32_t left, top, right, bottom;
} Box;

/* the slots of the original's frame, the last two are its own arguments */
typedef struct DrawWindowStack {
    uint8_t unused_00[0x10];
    uint32_t pos_x;             /* 0x10 */
    uint32_t alpha;             /* 0x14 */
    uint32_t left_end_offset;   /* 0x18 */
    uint32_t offset[2];         /* 0x1c */
    uint32_t size[2];           /* 0x24 */
    Box rect;                   /* 0x2c */
    Box slice_a;                /* 0x3c */
    Box left_end;               /* 0x4c */
    Box slice_c;                /* 0x5c */
    uint32_t unused_6c;
    Surface *target;            /* 0x70 */
    uint32_t pos_y;             /* 0x74 */
} DrawWindowStack;

/* draws the window as it opens, stands or closes. draw_style 1 narrows it in three slices:
 * two ends of 0x3c and the middle between them */
GAME_FN(0x461e40, THISCALL, void, Panel_DrawWindow,
        (Panel *self, Surface *target, Surface *image)) {
    DrawWindowStack *stack = (DrawWindowStack *)guest_frame();
    (void)target;

    VCALL(self, 0x1c, image);
    VCALL(image, SURFACE_SET_KEY_FROM_PIXEL, 0, 0);

    CALL(Panel_GetOpeningRect, self, stack->offset, &stack->rect, stack->size, &stack->alpha);
    CALL(Panel_GetPosition, self, &stack->pos_x, &stack->pos_y);

    if ((uint32_t)self->draw_style == 1) {
        uint32_t state_index = (uint32_t)self->state - 1;
        if (state_index > 4) return;

        if (state_index == PANEL_OPENING - 1) {
            uint32_t left = stack->rect.left;
            uint32_t top = stack->rect.top;
            uint32_t right = stack->rect.right;
            uint32_t bottom = stack->rect.bottom;
            int32_t progress = self->progress;
            uint32_t width_u, product_u;
            int32_t width, product, inset, half_width, half_inset;
            uint32_t center_offset, inset_offset;
            Surface *shown;

            if (progress >= 0x80) progress = 0x80;
            width_u = right - left;
            width = (int32_t)width_u;
            product_u = (width_u - 0x78u) * (uint32_t)progress;
            product = (int32_t)product_u;
            inset = product / 128;
            half_width = width / 2;
            half_inset = inset / 2;
            center_offset = (uint32_t)half_width - (uint32_t)half_inset;
            inset_offset = (uint32_t)half_inset - (uint32_t)half_width;

            stack->slice_a.right = right;
            stack->left_end.left = left;
            stack->left_end.right = left + 0x3cu;
            stack->left_end.top = top;
            stack->slice_a.top = top;
            stack->left_end.bottom = bottom;
            stack->slice_a.bottom = bottom;
            stack->slice_a.left = right - 0x3cu;
            stack->left_end_offset = center_offset;
            stack->slice_c.left = center_offset + left;
            stack->slice_c.top = top;
            stack->slice_c.bottom = bottom;
            stack->slice_c.right = inset_offset + right;

            shown = stack->target;
            VCALL(shown, 0x10, image,
                  center_offset + stack->pos_x, stack->pos_y, stack->alpha,
                  &stack->slice_c, 0, 0);

            VCALL(shown, 0x10, image,
                  stack->left_end_offset + stack->pos_x - 0x3cu, stack->pos_y, stack->alpha,
                  &stack->left_end, 0, 0);

            VCALL(shown, 0x10, image,
                  (uint32_t)half_inset + (uint32_t)half_width + stack->pos_x,
                  stack->pos_y, stack->alpha, &stack->slice_a, 0, 0);
            return;
        }

        if (state_index == PANEL_OPEN - 1) {
            Surface *shown = stack->target;
            VCALL(shown, SURFACE_COPY_KEYED, image,
                  stack->pos_x, stack->pos_y, 0, 0, 0);
            return;
        }

        if (state_index == PANEL_SWITCHING - 1 || state_index == PANEL_CLOSING - 1) {
            uint32_t left = stack->rect.left;
            uint32_t top = stack->rect.top;
            uint32_t right = stack->rect.right;
            uint32_t bottom = stack->rect.bottom;
            int32_t progress = self->progress;
            uint32_t remaining = 0x80u - (uint32_t)progress;
            uint32_t factor = ((int32_t)remaining > 0) ? remaining : 0u;
            uint32_t width_u, product_u;
            int32_t width, product, inset, half_width, half_inset;
            uint32_t center_offset, inset_offset;
            Surface *shown;

            width_u = right - left;
            width = (int32_t)width_u;
            product_u = (width_u - 0x78u) * factor;
            product = (int32_t)product_u;
            inset = product / 128;
            half_width = width / 2;
            half_inset = inset / 2;
            center_offset = (uint32_t)half_width - (uint32_t)half_inset;
            inset_offset = (uint32_t)half_inset - (uint32_t)half_width;

            stack->slice_c.right = right;
            stack->left_end.left = left;
            stack->left_end.right = left + 0x3cu;
            stack->left_end.top = top;
            stack->slice_c.top = top;
            stack->left_end.bottom = bottom;
            stack->slice_c.bottom = bottom;
            stack->slice_c.left = right - 0x3cu;
            stack->left_end_offset = center_offset;
            stack->slice_a.left = center_offset + left;
            stack->slice_a.top = top;
            stack->slice_a.bottom = bottom;
            stack->slice_a.right = inset_offset + right;

            shown = stack->target;
            VCALL(shown, 0x10, image,
                  center_offset + stack->pos_x, stack->pos_y, stack->alpha,
                  &stack->slice_a, 0, 0);

            VCALL(shown, 0x10, image,
                  stack->left_end_offset + stack->pos_x - 0x3cu, stack->pos_y, stack->alpha,
                  &stack->left_end, 0, 0);

            VCALL(shown, 0x10, image,
                  (uint32_t)half_inset + (uint32_t)half_width + stack->pos_x,
                  stack->pos_y, stack->alpha, &stack->slice_c, 0, 0);
            return;
        }
        return;
    }

    {
        uint32_t state_index = (uint32_t)self->state - 1;
        if (state_index > 4) return;

        if (state_index == PANEL_OPEN - 1) {
            Surface *shown = stack->target;
            VCALL(shown, SURFACE_COPY_KEYED, image,
                  stack->pos_x, stack->pos_y, 0, 0, 0);
            return;
        }

        if (state_index == PANEL_OPENING - 1 || state_index == PANEL_SWITCHING - 1 ||
            state_index == PANEL_CLOSING - 1) {
            Surface *shown = stack->target;
            VCALL(shown, 0x10, image,
                  stack->offset[0] + stack->pos_x, stack->offset[1] + stack->pos_y,
                  stack->alpha, &stack->rect,
                  stack->size, 0);
            return;
        }
    }
}
