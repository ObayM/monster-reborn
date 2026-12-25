#include "../types/asset_list.h"
#include "../types/dialogs.h"
#include "../pictures.h"

/* the stack frame slots the function uses */
typedef struct {
    uint32_t unused_00[4];
    int32_t width;              /* 0x10  of the strip, then of one icon */
    uint32_t index;             /* 0x14 */
    uint32_t alpha;             /* 0x18 */
    int32_t height;             /* 0x1c */
    uint32_t x;                 /* 0x20 */
    uint32_t y;                 /* 0x24 */
    uint32_t size[2];           /* 0x28 */
    uint32_t pos[2];            /* 0x30 */
    uint32_t part[4];           /* 0x38 */
    uint32_t unused_48;
    uint32_t target;            /* 0x4c  where the original's argument lies */
} Scratch;

static void use_icon(AttributeDialog *self, Layout *icons, Scratch *scratch) {
    void *numbers = self->icons.list.ref.obj;
    scratch->index = 0;
    VCALL(numbers, 0, &scratch->index);
    VCALL(icons, ASSETLIST_USE, scratch->index, 0xffffffffu);
    FIELD(uint32_t *, self, 0x110)[scratch->index] = 0;
}

/* Draws the six attribute icons, dimmed when unavailable, then the name of the current one. */
GAME_FN(0x442df0, THISCALL, uint32_t, AttributeDialog_Draw, (AttributeDialog *self, uint32_t target)) {
    Scratch *scratch = (Scratch *)guest_frame();

    CALL(Dialog_Draw, self, target);
    if (self->dialog.popup.fade != 0)
        return self->dialog.popup.fade;

    Layout *icons = &self->icons;
    use_icon(self, icons, scratch);
    uint32_t image = (uint32_t)((OwnedPtr *)self->icons.list.images.first)[scratch->index].ptr;
    PICTURE_SIZE(image, &scratch->width, &scratch->height);
    scratch->width = scratch->width / FIELD(int32_t, self->icons.list.names, 4);

    for (uint32_t i = 0; i < 6; i++) {
        uint32_t *pos = (uint32_t *)CALL(AttributeDialog_GetSlotPos, self, scratch->pos, i);
        uint32_t x = pos[0];
        uint32_t y = pos[1];
        scratch->x = x;
        scratch->y = y;
        uint32_t width = scratch->width;
        scratch->part[0] = i * width;
        scratch->part[3] = scratch->height;
        scratch->size[0] = width + width;
        uint32_t height = scratch->height;
        scratch->size[1] = height + height;
        scratch->part[1] = 0;
        scratch->part[2] = (i + 1) * width;
        scratch->alpha = 0x100;

        uint32_t bit = 1u << i;
        if (!(self->dialog.popup.answer & bit) || (self->chosen_time & 2)) {
            if (!(self->allowed & bit))
                scratch->alpha = 0x20;
            else if (i != (uint32_t)self->current)
                scratch->alpha = 0x80;
        }

        use_icon(self, icons, scratch);
        image = (uint32_t)((OwnedPtr *)self->icons.list.images.first)[scratch->index].ptr;
        DRAW_FADED(scratch->target, image, scratch->x, scratch->y, scratch->alpha, scratch->part, scratch->size);
    }

    int32_t current = self->current;
    if (current < 0)
        return current;

    void *name_style = self->name_style;
    image = VCALL(name_style, 8);
    PICTURE_SIZE(image, &scratch->width, &scratch->height);

    int32_t y = self->dialog.popup.y + 24;
    int32_t x = self->dialog.popup.x - scratch->width / 2;
    uint32_t screen = scratch->target;
    uint32_t screen_vtbl = FIELD(uint32_t, screen, 0);
    uint32_t text = VCALL(name_style, 8);
    return CALL_THIS(FIELD(uint32_t, screen_vtbl, 0x4c), screen, text, x, y, 0, 0, 0);
}
