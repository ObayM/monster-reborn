#include "../decomp.h"

/* maps a slot index to a screen position, or dispatches special indices (-3, -2, <0, 0x32, 0x33) to the CardAlbum_PointAtButton handler */
GAME_FN(0x47e1a0, THISCALL, void, CardAlbum_PointAt, (uint32_t self, int32_t idx)) {
    char flag = FIELD(char, self, 0x43d);
    if (flag != 0 && idx == -3) {
        CALL(CardAlbum_PointAtButton, self, 0xd);
        return;
    }
    if (flag != 0 && idx == -2) {
        CALL(CardAlbum_PointAtButton, self, 0x10);
        return;
    }
    if (idx < 0) {
        CALL(CardAlbum_PointAtButton, self, 1);
        return;
    }
    if (idx < 0x32) {
        int32_t w = CardArt_MiniWidth;
        int32_t h = CardArt_MiniHeight;
        int32_t x = (idx % 10) * 0x37 + FIELD(int32_t, self, 0x41c) + w / 2;
        int32_t y = (idx / 10) * 0x57 + FIELD(int32_t, self, 0x420) + h / 2;
        CALL_THIS(AT_PointerGlide_StartIfKeysUsed, Pointer_Object, x, y);
        return;
    }
    if (idx == 0x32) {
        CALL(CardAlbum_PointAtButton, self, 5);
        return;
    }
    if (idx == 0x33) {
        CALL(CardAlbum_PointAtButton, self, 7);
    }
}
