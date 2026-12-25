#include "../pictures.h"
#include "../types/popup.h"

/* Tells whether the mouse is on the button, judged on the picture the button is drawn with. */
static int32_t Div2Signed(uint32_t value) {
    uint32_t adjusted = value + (value >> 31);
    return (int32_t)((adjusted >> 1) | (adjusted & 0x80000000u));
}

GAME_FN(0x43e5f0, THISCALL, uint32_t, DialogButton_HitTest, (DialogButton *self)) {
    SharedRef ref;
    uint32_t mouse_x, mouse_y, picture_w, picture_h;
    uint32_t game_ref, game;
    uint32_t index1, index2;
    uint32_t pictures;

    /* which game the mouse is on, and where the mouse is inside it */
    game_ref = CALL_THIS(*(uint32_t *)(self->control.vtbl + 0x24), self, &ref);
    game = *(uint32_t *)(game_ref + 4);
    CALL_THIS(*(uint32_t *)(*(uint32_t *)game + 4), (void *)game, &mouse_x, &mouse_y);

    /* let go of the reference; its own destructor puts the base table in place first */
    ref.vtbl = ADDR(MouseRef_Vtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            if (ref.obj != 0) {
                void *owned = ref.obj;
                CALL_THIS(*(uint32_t *)(*(uint32_t *)owned + 0x24), owned, 1);
            }
        } else {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        }
    }

    /* select the button's picture in the list and measure it */
    pictures = DialogButton_Pictures;

    index1 = self->kind << 2;
    {
        uint32_t converter = *(uint32_t *)(pictures + 0x50);
        CALL_THIS(*(uint32_t *)(*(uint32_t *)converter), (void *)converter, &index1);
    }
    CALL_THIS(*(uint32_t *)(*(uint32_t *)pictures + 8), (void *)pictures, index1, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(pictures + 0x28) + index1 * 4) = 0;
    {
        uint32_t picture = *(uint32_t *)(*(uint32_t *)(pictures + 0x60) + index1 * 8 + 4);
        CALL_THIS(*(uint32_t *)(*(uint32_t *)picture + 0x38), (void *)picture, &picture_w, &picture_h);
    }

    /* place the point relative to the middle of the picture */
    {
        int32_t half_width = Div2Signed(picture_w);
        uint32_t new_mouse_x = mouse_x + (uint32_t)half_width - self->control.x - self->control.origin_x;
        int32_t half_height = Div2Signed(picture_h);
        uint32_t new_mouse_y;
        mouse_x = new_mouse_x;
        new_mouse_y = mouse_y + (uint32_t)half_height - self->control.y - self->control.origin_y;
        mouse_y = new_mouse_y;
    }

    /* select the picture again and ask it whether the point is on it */
    pictures = DialogButton_Pictures;

    index2 = self->kind << 2;
    {
        uint32_t converter = *(uint32_t *)(pictures + 0x50);
        CALL_THIS(*(uint32_t *)(*(uint32_t *)converter), (void *)converter, &index2);
    }
    CALL_THIS(*(uint32_t *)(*(uint32_t *)pictures + 8), (void *)pictures, index2, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(pictures + 0x28) + index2 * 4) = 0;
    {
        uint32_t picture = *(uint32_t *)(*(uint32_t *)(pictures + 0x60) + index2 * 8 + 4);
        uint32_t hit = CALL_THIS(*(uint32_t *)(*(uint32_t *)picture + 0x6c), (void *)picture, mouse_x, mouse_y);
        return hit != 0 ? 1u : 0u;
    }
}
