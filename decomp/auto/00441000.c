#include "../types/asset_list.h"
#include "../types/dialogs.h"
#include "../pictures.h"

/* Draws the two faces of the coin side by side over the window, showing the picture the animation is on */
GAME_FN(0x441000, THISCALL, void, CoinDialog_Draw, (CoinDialog *self, uint32_t target)) {
    int32_t index = 0;
    int32_t width = 0;
    int32_t height = 0;
    int32_t coin = 0;
    int32_t part[4];
    int32_t offset = 0;

    CALL(Dialog_Draw, self, target);

    if (self->dialog.popup.fade != 0)
        return;

    index = 0;
    VCALL(self->coins.list.ref.obj, 0, &index);
    VCALL(&self->coins, ASSETLIST_USE, index, 0xffffffffu);
    FIELD(uint32_t *, &self->coins, 0x28)[index] = 0;

    void *image = ((OwnedPtr *)self->coins.list.images.first)[index].ptr;
    PICTURE_SIZE((uint32_t)image, &width, &height);

    /* the first number of the list's first picture is how many coin faces the strip has */
    width = width / FIELD(int32_t, self->coins.list.names, 4);

    coin = 0;
    offset = 0;
    do {
        int32_t face = coin != 0 ? 13 : 6;
        part[0] = face * width;
        part[1] = 0;
        part[2] = (face + 1) * width;
        part[3] = height;

        int highlighted = coin == self->highlighted && (self->chosen_time & 2) == 0;

        index = 0;
        VCALL(self->coins.list.ref.obj, 0, &index);
        VCALL(&self->coins, ASSETLIST_USE, index, 0xffffffffu);
        FIELD(uint32_t *, &self->coins, 0x28)[index] = 0;

        int32_t y = self->dialog.popup.height / 2 - height / 2 + self->dialog.popup.y - 25;
        int32_t x = self->dialog.popup.x - width / 2 + offset - 50;

        image = ((OwnedPtr *)self->coins.list.images.first)[index].ptr;

        if (highlighted)
            VCALL(target, 0x4c, image, x, y, part, 0, 0);
        else
            DRAW_FADED(target, image, x, y, 0x80, part, 0);

        offset += 100;
        coin += 1;
    } while (offset < 200);
}
