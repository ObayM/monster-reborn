#include "../types/lan_screen.h"
#include "../pictures.h"

/* Moves the mouse pointer onto one of the screen's buttons. */
GAME_FN(0x420590, THISCALL, void, LanScreen_PointAtButton, (LanScreen *self, uint32_t button)) {
    /* a and b hold picture sizes; which of them is the width swaps with the row.
     * the original also uses its argument slot as scratch and as an output */
    int32_t a, b;
    uint32_t spots, x, y, half;

    if (button == 0) {
        spots = self->pictures.list.names;
        int32_t sum = (int32_t)(FIELD(uint32_t, spots, 0x2c) + FIELD(uint32_t, spots, 0x24));
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, sum / 1000, sum / 1000, sum % 1000);
        return;
    }

    if (button == 1) {
        uint32_t picture = CALL(ImageList_Get, &self->pictures.list, 6);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, picture, 0), 0x38), picture, &a, &button);

        int32_t spot = FIELD(int32_t, self->pictures.list.names, 0x34);
        y = (uint32_t)(spot % 1000 + (int32_t)button / 2);
        x = (uint32_t)(spot / 1000 + a / 2);
        half = (uint32_t)(a >> 31);
    } else {
        uint32_t row;
        if (button == 2 || button == 3) {
            row = button == 2 ? 9 : 10;
        } else {
            if ((int32_t)button < 4)
                return;
            uint32_t first = (uint32_t)(uintptr_t)self->games.first;
            uint32_t count = first ? (uint32_t)((int32_t)(FIELD(uint32_t, &self->games, 0x08) - first) >> 4) : 0;
            if (button >= count + 4u)
                return;
            row = 14;
        }

        Layout *pictures = &self->pictures;
        uint32_t panel = (uint32_t)(uintptr_t)pictures->list.ref.obj;
        uint32_t pick = row;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, panel, 0), 0), panel, &pick);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, pictures, 0), 8), pictures, pick, 0xffffffffu);
        FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), pick * 4u) = 0;

        uint32_t item = FIELD(uint32_t, pictures->list.images.first, pick * 8u + 4u);
        int32_t *first_out = row == 14 ? &a : &b;
        int32_t *second_out = row == 14 ? &b : &a;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, item, 0), 0x38), item, first_out, second_out);

        spots = self->pictures.list.names;
        int32_t spot = FIELD(int32_t, spots, row == 14 ? 0x74 : row * 8u + 4u);
        int32_t sum = (int32_t)(FIELD(uint32_t, spots, 0x0c) + (uint32_t)spot);
        int32_t top = row == 14 ? b : a;
        int32_t left = row == 14 ? a : b;
        y = (uint32_t)(spot % 1000) + (uint32_t)self->slide_y + (uint32_t)(top / 2);
        x = (uint32_t)(sum / 1000 + left / 2);
        half = (uint32_t)(left >> 31);
    }

    CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, half, x, y);
}
