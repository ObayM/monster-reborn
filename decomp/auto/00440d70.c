#include "../types/asset_list.h"
#include "../types/dialogs.h"
#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/surface.h"

/* the stack frame slots the function uses */
typedef struct {
    int32_t index;              /* 0x00  the picture of the two coins */
    int32_t width;              /* 0x04  of the strip, then of one coin */
    int32_t coin;               /* 0x08 */
    int32_t pointer_y;          /* 0x0c */
    int32_t pointer_x;          /* 0x10 */
    int32_t offset;             /* 0x14  100 for each coin */
    int32_t height;             /* 0x18 */
    uint32_t image;             /* 0x1c */
    uint32_t image_vtbl;        /* 0x20 */
    uint32_t unused_24;
    int32_t center_y;           /* 0x28 */
} Scratch;

static uint32_t coin_picture(CoinDialog *self, int32_t *slot) {
    *slot = 0;
    VCALL(self->coins.list.ref.obj, 0, slot);
    int32_t index = *slot;
    VCALL(&self->coins, ASSETLIST_USE, index, 0xffffffffu);
    FIELD(uint32_t *, &self->coins, 0x28)[index] = 0;
    return (uint32_t)((OwnedPtr *)self->coins.list.images.first)[index].ptr;
}

/* while the dialog is open, highlights the coin under the pointer and answers with it when it is chosen */
GAME_FN(0x440d70, THISCALL, void, CoinDialog_HandleInput, (CoinDialog *self, void *input)) {
    Scratch *scratch = (Scratch *)guest_frame();
    VCALL(input, 4, &scratch->pointer_x, &scratch->pointer_y);

    self->highlighted = -1;
    if (!(uint8_t)VCALL(self, POPUP_HIT_TEST))
        return;

    uint32_t image = coin_picture(self, &scratch->index);
    PICTURE_SIZE(image, &scratch->width, &scratch->height);
    int32_t size = scratch->width / FIELD(int32_t, self->coins.list.names, 4);
    scratch->coin = 0;
    scratch->offset = 0;
    scratch->width = size;

    do {
        int32_t center_x = self->dialog.popup.x + scratch->offset - 50;
        int32_t center_y = self->dialog.popup.height / 2 + self->dialog.popup.y - 25;
        int32_t face = scratch->coin != 0 ? 13 : 6;
        scratch->center_y = center_y;

        if (scratch->pointer_x >= center_x - scratch->width / 2
            && scratch->pointer_x < center_x + scratch->width / 2
            && scratch->pointer_y >= center_y - scratch->height / 2
            && scratch->pointer_y < center_y + scratch->height / 2) {
            image = coin_picture(self, &scratch->index);
            scratch->image = image;
            scratch->image_vtbl = FIELD(uint32_t, image, 0);

            int32_t hit_y = scratch->pointer_y + scratch->height / 2 - scratch->center_y;
            int32_t hit_x = face * scratch->width + scratch->width / 2 - center_x + scratch->pointer_x;
            if (CALL_THIS(FIELD(uint32_t, scratch->image_vtbl, SURFACE_GET_PIXEL_OPACITY), image, hit_x, hit_y)) {
                int32_t coin = scratch->coin;
                self->highlighted = coin;
                if ((uint8_t)VCALL(input, MOUSE_IS_PRESSED2)
                    || (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM)) {
                    self->dialog.popup.done = 1;
                    self->dialog.popup.answer = coin;
                    VCALL(input, 0x18);
                    CALL(Sound_PlayMenu, 1);
                }
            }
        }

        scratch->coin++;
        scratch->offset += 100;
    } while (scratch->offset < 200);
}
