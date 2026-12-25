#include "../decomp.h"

/* Moves the mouse pointer onto one of the screen's buttons. */
GAME_FN(0x420590, THISCALL, void, LanScreen_PointAtButton, (uint8_t *self, uint32_t param)) {
    /* the original also uses its argument slot as scratch and as an output */
    int32_t a, b;
    uint32_t d, x, y, half;

    if (param == 0) {
        d = FIELD(uint32_t, self, 0x18);
        int32_t sum = (int32_t)(FIELD(uint32_t, d, 0x2c) + FIELD(uint32_t, d, 0x24));
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, sum / 1000, sum / 1000, sum % 1000);
        return;
    }

    if (param == 1) {
        uint32_t obj = CALL(ImageList_Get, self + 0x10, 6);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x38), obj, &a, &param);

        int32_t t = FIELD(int32_t, FIELD(uint32_t, self, 0x18), 0x34);
        y = (uint32_t)(t % 1000 + (int32_t)param / 2);
        x = (uint32_t)(t / 1000 + a / 2);
        half = (uint32_t)(a >> 31);
    } else {
        uint32_t row;
        if (param == 2 || param == 3) {
            row = param == 2 ? 9 : 10;
        } else {
            if ((int32_t)param < 4)
                return;
            uint32_t first = FIELD(uint32_t, self, 0xbfc);
            uint32_t count = first ? (uint32_t)((int32_t)(FIELD(uint32_t, self, 0xc00) - first) >> 4) : 0;
            if (param >= count + 4u)
                return;
            row = 14;
        }

        uint8_t *list = self + 0x10;
        uint32_t obj = FIELD(uint32_t, self, 0x60);
        uint32_t pick = row;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, &pick);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, list, 0), 8), list, pick, 0xffffffffu);
        FIELD(uint32_t, FIELD(uint32_t, list, 0x28), pick * 4u) = 0;

        uint32_t item = FIELD(uint32_t, FIELD(uint32_t, list, 0x60), pick * 8u + 4u);
        int32_t *first_out = row == 14 ? &a : &b;
        int32_t *second_out = row == 14 ? &b : &a;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, item, 0), 0x38), item, first_out, second_out);

        d = FIELD(uint32_t, self, 0x18);
        int32_t field = FIELD(int32_t, d, row == 14 ? 0x74 : row * 8u + 4u);
        int32_t sum = (int32_t)(FIELD(uint32_t, d, 0x0c) + (uint32_t)field);
        int32_t top = row == 14 ? b : a;
        int32_t left = row == 14 ? a : b;
        y = (uint32_t)(field % 1000) + FIELD(uint32_t, self, 0xcc) + (uint32_t)(top / 2);
        x = (uint32_t)(sum / 1000 + left / 2);
        half = (uint32_t)(left >> 31);
    }

    CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, half, x, y);
}
