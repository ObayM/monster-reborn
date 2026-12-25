#include "../pictures.h"
#include "../types/popup.h"
#include "../types/surface.h"

/* half of a size, rounded towards zero */
static int32_t half(uint32_t size) {
    return (int32_t)(size + (size >> 31)) >> 1;
}

static void drop_mouse_ref(SharedRef *ref) {
    ref->vtbl = ADDR(MouseRef_Vtable);
    if (ref->next) {
        if (ref->next == ref) {
            if (ref->obj)
                VCALL(ref->obj, 0x24, 1);
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
    }
}

/* Tells whether the mouse is on the button, judged on the picture the button is drawn with. */
GAME_FN(0x43e5f0, THISCALL, uint32_t, DialogButton_HitTest, (DialogButton *self)) {
    SharedRef ref;
    uint32_t x, y, width, height;

    SharedRef *mouse = (SharedRef *)VCALL(self, 0x24, &ref);
    VCALL(mouse->obj, 4, &x, &y);
    drop_mouse_ref(&ref);

    int32_t measured = self->kind << 2;
    uint32_t button = picture((void *)DialogButton_Pictures, &measured);
    PICTURE_SIZE(button, &width, &height);

    /* from the top left corner of the picture, which is centered on the button */
    x = x + half(width) - self->control.x - self->control.origin_x;
    y = y + half(height) - self->control.y - self->control.origin_y;

    int32_t tested = self->kind << 2;
    button = picture((void *)DialogButton_Pictures, &tested);
    return VCALL(button, SURFACE_GET_PIXEL_OPACITY, x, y) != 0;
}
