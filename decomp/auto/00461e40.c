#include "../types/panel.h"

/* the stack slots Panel_DrawWindow uses for the opening rectangle, its position and three pieces */
typedef struct DrawWindowStack {
    uint32_t unknown_00[4];     /* 0x00 */
    uint32_t pos_x;             /* 0x10 */
    uint32_t alpha;             /* 0x14 */
    uint32_t middle_offset;     /* 0x18 */
    uint32_t offset[2];         /* 0x1c */
    uint32_t size[2];           /* 0x24 */
    uint32_t rect[4];           /* 0x2c */
    uint32_t part_a[4];         /* 0x3c */
    uint32_t part_b[4];         /* 0x4c */
    uint32_t part_c[4];         /* 0x5c */
    uint32_t unknown_6c;        /* 0x6c */
    uint32_t surface;           /* 0x70 */
    uint32_t pos_y;             /* 0x74 */
} DrawWindowStack;
_Static_assert(sizeof(DrawWindowStack) == 0x78, "DrawWindowStack");
_Static_assert(offsetof(DrawWindowStack, rect) == 0x2c, "DrawWindowStack.rect");
_Static_assert(offsetof(DrawWindowStack, surface) == 0x70, "DrawWindowStack.surface");

/* draws a UI element onto a target surface, optionally split into three parts */
GAME_FN(0x461e40, THISCALL, void, Panel_DrawWindow,
        (Panel *self, uint8_t *target, uint8_t *obj)) {
    DrawWindowStack *stack = (DrawWindowStack *)guest_frame();
    uint32_t obj_arg = (uint32_t)(uintptr_t)obj;
    (void)target;

    VCALL(self, 0x1c, obj_arg);
    VCALL(obj, 0x64, 0, 0);

    CALL(Panel_GetOpeningRect, self, stack->offset, stack->rect, stack->size, &stack->alpha);
    CALL(Panel_GetPosition, self, &stack->pos_x, &stack->pos_y);

    if ((uint32_t)self->draw_style == 1) {
        uint32_t state_index = (uint32_t)self->state - 1;
        if (state_index > 4) return;

        if (state_index == PANEL_OPENING - 1) {
            uint32_t left = stack->rect[0];
            uint32_t top = stack->rect[1];
            uint32_t right = stack->rect[2];
            uint32_t bottom = stack->rect[3];
            int32_t progress = self->progress;
            uint32_t width_u, product_u;
            int32_t width, product, inset, half_width, half_inset;
            uint32_t center_offset, inset_offset, surface;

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

            stack->part_a[2] = right;
            stack->part_b[0] = left;
            stack->part_b[2] = left + 0x3cu;
            stack->part_b[1] = top;
            stack->part_a[1] = top;
            stack->part_b[3] = bottom;
            stack->part_a[3] = bottom;
            stack->part_a[0] = right - 0x3cu;
            stack->middle_offset = center_offset;
            stack->part_c[0] = center_offset + left;
            stack->part_c[1] = top;
            stack->part_c[3] = bottom;
            stack->part_c[2] = inset_offset + right;

            surface = stack->surface;
            VCALL((void *)(uintptr_t)surface, 0x10, obj_arg,
                  center_offset + stack->pos_x, stack->pos_y, stack->alpha,
                  (uint32_t)(uintptr_t)stack->part_c, 0, 0);

            VCALL((void *)(uintptr_t)surface, 0x10, obj_arg,
                  stack->middle_offset + stack->pos_x - 0x3cu, stack->pos_y, stack->alpha,
                  (uint32_t)(uintptr_t)stack->part_b, 0, 0);

            VCALL((void *)(uintptr_t)surface, 0x10, obj_arg,
                  (uint32_t)half_inset + (uint32_t)half_width + stack->pos_x,
                  stack->pos_y, stack->alpha, (uint32_t)(uintptr_t)stack->part_a, 0, 0);
            return;
        }

        if (state_index == PANEL_OPEN - 1) {
            uint32_t surface = stack->surface;
            VCALL((void *)(uintptr_t)surface, 0x08, obj_arg,
                  stack->pos_x, stack->pos_y, 0, 0, 0);
            return;
        }

        if (state_index == PANEL_SWITCHING - 1 || state_index == PANEL_CLOSING - 1) {
            uint32_t left = stack->rect[0];
            uint32_t top = stack->rect[1];
            uint32_t right = stack->rect[2];
            uint32_t bottom = stack->rect[3];
            int32_t progress = self->progress;
            uint32_t remaining = 0x80u - (uint32_t)progress;
            uint32_t factor = ((int32_t)remaining > 0) ? remaining : 0u;
            uint32_t width_u, product_u;
            int32_t width, product, inset, half_width, half_inset;
            uint32_t center_offset, inset_offset, surface;

            width_u = right - left;
            width = (int32_t)width_u;
            product_u = (width_u - 0x78u) * factor;
            product = (int32_t)product_u;
            inset = product / 128;
            half_width = width / 2;
            half_inset = inset / 2;
            center_offset = (uint32_t)half_width - (uint32_t)half_inset;
            inset_offset = (uint32_t)half_inset - (uint32_t)half_width;

            stack->part_c[2] = right;
            stack->part_b[0] = left;
            stack->part_b[2] = left + 0x3cu;
            stack->part_b[1] = top;
            stack->part_c[1] = top;
            stack->part_b[3] = bottom;
            stack->part_c[3] = bottom;
            stack->part_c[0] = right - 0x3cu;
            stack->middle_offset = center_offset;
            stack->part_a[0] = center_offset + left;
            stack->part_a[1] = top;
            stack->part_a[3] = bottom;
            stack->part_a[2] = inset_offset + right;

            surface = stack->surface;
            VCALL((void *)(uintptr_t)surface, 0x10, obj_arg,
                  center_offset + stack->pos_x, stack->pos_y, stack->alpha,
                  (uint32_t)(uintptr_t)stack->part_a, 0, 0);

            VCALL((void *)(uintptr_t)surface, 0x10, obj_arg,
                  stack->middle_offset + stack->pos_x - 0x3cu, stack->pos_y, stack->alpha,
                  (uint32_t)(uintptr_t)stack->part_b, 0, 0);

            VCALL((void *)(uintptr_t)surface, 0x10, obj_arg,
                  (uint32_t)half_inset + (uint32_t)half_width + stack->pos_x,
                  stack->pos_y, stack->alpha, (uint32_t)(uintptr_t)stack->part_c, 0, 0);
            return;
        }
        return;
    }

    {
        uint32_t state_index = (uint32_t)self->state - 1;
        if (state_index > 4) return;

        if (state_index == PANEL_OPEN - 1) {
            uint32_t surface = stack->surface;
            VCALL((void *)(uintptr_t)surface, 0x08, obj_arg,
                  stack->pos_x, stack->pos_y, 0, 0, 0);
            return;
        }

        if (state_index == PANEL_OPENING - 1 || state_index == PANEL_SWITCHING - 1 ||
            state_index == PANEL_CLOSING - 1) {
            uint32_t surface = stack->surface;
            VCALL((void *)(uintptr_t)surface, 0x10, obj_arg,
                  stack->offset[0] + stack->pos_x, stack->offset[1] + stack->pos_y,
                  stack->alpha, (uint32_t)(uintptr_t)stack->rect,
                  (uint32_t)(uintptr_t)stack->size, 0);
            return;
        }
    }
}
