#include "../types/dialogs.h"

/* Draws the two faces of the coin side by side over the window, showing the picture the animation is on */
GAME_FN(0x441000, THISCALL, void, CoinDialog_Draw, (CoinDialog *self, uint8_t *arg)) {
    int32_t frame = 0;
    int32_t picture_width = 0;
    int32_t picture_height = 0;
    int32_t row = 0;
    int32_t rect[4];
    int32_t offset = 0;
    int32_t face;
    int32_t highlighted;
    int32_t x;
    int32_t y;
    void *surface;
    uint32_t *vtable;
    uint32_t *arg_vtable;

    CALL(Dialog_Draw, self, arg);

    if (self->dialog.popup.fade != 0)
        return;

    frame = 0;
    {
        void *frame_source = self->coins.list.ref.obj;
        vtable = (uint32_t *)*(uint32_t *)frame_source;
        CALL_THIS(vtable[0], frame_source, &frame);
    }
    vtable = (uint32_t *)*(uint32_t *)&self->coins;
    CALL_THIS(vtable[2], &self->coins, frame, 0xffffffffu);
    *(uint32_t *)(FIELD(uint32_t, self, 0x110) + (uint32_t)frame * 4u) = 0;

    surface = ((OwnedPtr *)self->coins.list.images.first)[frame].ptr;
    vtable = (uint32_t *)*(uint32_t *)surface;
    CALL_THIS(vtable[0x38 / 4], surface, &picture_width, &picture_height);

    picture_width = picture_width / *(int32_t *)(self->coins.list.names + 4);

    row = 0;
    offset = 0;
    do {
        face = (row != 0) ? 13 : 6;
        rect[0] = (int32_t)((uint32_t)face * (uint32_t)picture_width);
        rect[1] = 0;
        rect[2] = (int32_t)((uint32_t)(face + 1) * (uint32_t)picture_width);
        rect[3] = picture_height;

        highlighted = (row == self->highlighted) && ((*(uint8_t *)&self->chosen_time & 2) == 0);

        frame = 0;
        {
            void *frame_source = self->coins.list.ref.obj;
            vtable = (uint32_t *)*(uint32_t *)frame_source;
            CALL_THIS(vtable[0], frame_source, &frame);
        }
        vtable = (uint32_t *)*(uint32_t *)&self->coins;
        CALL_THIS(vtable[2], &self->coins, frame, 0xffffffffu);
        *(uint32_t *)(FIELD(uint32_t, self, 0x110) + (uint32_t)frame * 4u) = 0;

        y = (int32_t)((uint32_t)(self->dialog.popup.height / 2) - (uint32_t)(picture_height / 2)
                      + (uint32_t)self->dialog.popup.y - 0x19u);
        x = (int32_t)((uint32_t)self->dialog.popup.x - (uint32_t)(picture_width / 2)
                      + (uint32_t)offset - 0x32u);

        surface = ((OwnedPtr *)self->coins.list.images.first)[frame].ptr;
        arg_vtable = (uint32_t *)*(uint32_t *)arg;

        if (highlighted)
            CALL_THIS(arg_vtable[0x4c / 4], arg, surface, x, y, rect, 0, 0);
        else
            CALL_THIS(arg_vtable[0x48 / 4], arg, surface, x, y, 0x80u, rect, 0, 0);

        offset += 100;
        row += 1;
    } while (offset < 200);
}
