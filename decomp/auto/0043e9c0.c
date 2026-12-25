#include "../pictures.h"
#include "../types/popup.h"
#include "../types/surface.h"

static uint32_t button_picture(uint32_t pictures, int32_t index) {
    return picture((void *)pictures, &index);
}

/* where a picture of this size goes to be centered on the button */
static int32_t left_of(const DialogButton *self, uint32_t width) {
    return self->control.x - (int32_t)width / 2 + self->control.origin_x;
}

static int32_t top_of(const DialogButton *self, uint32_t height) {
    return self->control.y - (int32_t)height / 2 + self->control.origin_y;
}

/* draws the button: its picture, the frame pieces while it is hovered or pressed, and the growing highlight around the text */
GAME_FN(0x43e9c0, THISCALL, uint32_t, DialogButton_Draw, (DialogButton *self, uint32_t target)) {
    uint32_t width, height;
    uint32_t image = button_picture(DialogButton_Pictures, self->kind << 2);
    PICTURE_SIZE(image, &width, &height);

    uint32_t kind = self->kind;
    if (kind == 3) {
        if (self->hover_time != 0 || self->press_time != 0) {
            image = button_picture(DialogButton_Pictures, 15);
            PICTURE_SIZE(image, &width, &height);
            if (self->held == 0 && self->press_time == 0) {
                int32_t alpha = self->hover_time << 4;
                if (alpha > 0x100)
                    alpha = 0x100;
                image = button_picture(DialogButton_Pictures, self->kind * 4 + 3);
                VCALL(target, SURFACE_DRAW_FADED, image, left_of(self, width), top_of(self, height) + 3,
                      alpha, 0, 0, 0);
            } else {
                image = button_picture(DialogButton_Pictures, self->kind * 4 + 4);
                VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height) + 3, 0, 0, 0);
            }
        }
        image = button_picture(DialogButton_Pictures, self->kind * 4 + 1);
        PICTURE_SIZE(image, &width, &height);

        if (self->hover_time != 0 || self->press_time != 0) {
            image = button_picture(DialogButton_Pictures, self->kind * 4 + 2);
            VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height) - 9, 0, 0, 0);
            image = button_picture(DialogButton_Pictures, self->kind * 4 + 2);
            VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height) + 14, 0, 0, 0);
        } else {
            if (self->unknown_34 == 0) {
                image = button_picture(DialogButton_Pictures, self->kind * 4 + 1);
                VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height) - 9, 0, 0, 0);
            }
            image = button_picture(DialogButton_Pictures, self->kind * 4 + 1);
            VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height) + 14, 0, 0, 0);
        }

        if (self->press_time != 0)
            self->press_time -= 0x40;
        return 0;
    }

    if (self->press_time != 0) {
        self->press_time -= 0x20;
        image = button_picture(DialogButton_Pictures, kind * 4 + 3);
        VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height), 0, 0, 0);

        int32_t step = (0xe0 - self->press_time) / 32;
        if (step > 3)
            step = 3;
        image = button_picture(DialogButton_Pictures, step + 17);
        PICTURE_SIZE(image, &width, &height);
        /* the second number of the button's hover picture in the list */
        uint32_t names = FIELD(uint32_t, DialogButton_Pictures, 8);
        int32_t shift = FIELD(int32_t, names, (self->kind << 5) + 0x14);
        image = button_picture(DialogButton_Pictures, step + 17);
        return VCALL(target, 0x4c, image, left_of(self, width) + shift, top_of(self, height), 0, 0, 0);
    }

    if (self->hover_time == 0)
        image = button_picture(DialogButton_Pictures, kind * 4 + 1);
    else if (self->held != 0)
        image = button_picture(DialogButton_Pictures, kind * 4 + 3);
    else
        image = button_picture(DialogButton_Pictures, kind * 4 + 2);
    return VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height), 0, 0, 0);
}
