#include "../decomp.h"

/* Handles directional key presses to move the selection index stored at +0x42c */
GAME_FN(0x47e280, THISCALL, void, CardAlbum_HandleKeys, (uint32_t self)) {
#define KEY(n) ((uint8_t)CALL(Keys_IsPressed, (uint32_t)Keys_Object, (n)))
#define SETSEL(v) CALL(CardAlbum_PointAt, self, (uint32_t)(v))
    int32_t sel = FIELD(int32_t, self, 0x42c);
    if (sel == -3) {
        if (KEY(3)) SETSEL(0x33);
        if (KEY(1)) SETSEL(0x31);
        return;
    }
    if (sel == -2) {
        if (KEY(4)) SETSEL(0x32);
        if (KEY(1)) SETSEL(0x28);
        return;
    }
    if (sel < 0) {
        if (KEY(4)) SETSEL(-1);
        if (KEY(1)) SETSEL(-1);
        if (KEY(2)) SETSEL(9);
        return;
    }
    if (sel < 0x32) {
        if (KEY(3)) sel--;
        if (KEY(4)) sel++;
        if (KEY(1)) sel -= 10;
        if (KEY(2)) sel += 10;
        if (sel < 0) {
            sel = -1;
        } else if (sel >= 0x32) {
            sel = (sel % 10 >= 5) + 0x32;
        }
        if (sel == FIELD(int32_t, self, 0x42c)) return;
        SETSEL(sel);
        return;
    }
    if (sel == 0x33) {
        if (KEY(3)) SETSEL(0x32);
        if (KEY(4)) SETSEL(-3);
    } else {
        if (KEY(3)) SETSEL(-2);
        if (KEY(4)) SETSEL(0x33);
    }
    if (KEY(1)) {
        int32_t cur = FIELD(int32_t, self, 0x42c);
        SETSEL(0x32 - (cur != 0x32 ? 1 : 10));
    }
#undef KEY
#undef SETSEL
}
