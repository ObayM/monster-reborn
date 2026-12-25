#include "../types/asset_list.h"
#include "../types/lan_screen.h"
#include "../pictures.h"
#include "../types/surface.h"

/* Moves the mouse pointer onto one of the screen's buttons. */
GAME_FN(0x420590, THISCALL, void, LanScreen_PointAtButton, (LanScreen *self, uint32_t button)) {
    /* first and second take picture sizes; which of them is the width swaps with the row.
     * the original also uses its argument slot as scratch and as an output */
    int32_t first, second;
    uint32_t x, y, half;

    if (button == 0) {
        int32_t *spots = (int32_t *)self->pictures.list.names;
        int32_t sum = spots[11] + spots[9];
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, sum / 1000, sum / 1000, sum % 1000);
        return;
    }

    if (button == 1) {
        uint32_t picture = CALL(ImageList_Get, &self->pictures.list, 6);
        VCALL(picture, SURFACE_GET_SIZE, &first, &button);

        int32_t spot = FIELD(int32_t, self->pictures.list.names, 0x34);
        y = spot % 1000 + (int32_t)button / 2;
        x = spot / 1000 + first / 2;
        half = (uint32_t)(first >> 31);
    } else {
        uint32_t row;
        if (button == 2 || button == 3) {
            row = button == 2 ? 9 : 10;
        } else {
            if ((int32_t)button < 4)
                return;
            SharedRef *games = (SharedRef *)self->games.first;
            uint32_t count = games != NULL ? (SharedRef *)self->games.last - games : 0;
            if (button >= count + 4)
                return;
            row = 14;
        }

        Layout *pictures = &self->pictures;
        uint32_t picked = row;
        VCALL(pictures->list.ref.obj, 0, &picked);
        VCALL(pictures, ASSETLIST_USE, picked, 0xffffffff);
        ((int32_t *)((AssetList *)pictures)->age.data)[picked] = 0;

        void *item = ((OwnedPtr *)pictures->list.images.first)[picked].ptr;
        int32_t *first_out = row == 14 ? &first : &second;
        int32_t *second_out = row == 14 ? &second : &first;
        VCALL(item, SURFACE_GET_SIZE, first_out, second_out);

        int32_t *spots = (int32_t *)self->pictures.list.names;
        int32_t spot = spots[row == 14 ? 29 : row * 2 + 1];
        int32_t sum = spots[3] + spot;
        int32_t height = row == 14 ? second : first;
        int32_t width = row == 14 ? first : second;
        y = spot % 1000 + self->slide_y + height / 2;
        x = sum / 1000 + width / 2;
        half = (uint32_t)(width >> 31);
    }

    CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, half, x, y);
}
