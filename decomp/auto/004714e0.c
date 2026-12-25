#include "../pictures.h"

/* handles the mouse wheel over the file list: moves the scroll value by one and refreshes the scroll bar */
GAME_FN(0x4714e0, THISCALL, uint32_t, ListScreen_HandleWheel, (uint32_t self)) {
    int32_t picture = 0, width = 0, height = 0, mouse_x = 0, mouse_y = 0;
    uint32_t obj, fn;
    int32_t left, top, right, bottom, wheel;
    uint32_t scroll;

    obj = FIELD(uint32_t, self, 0x60);
    fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0);
    CALL_THIS(fn, obj, &picture);

    obj = self + 0x10;
    fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 8);
    CALL_THIS(fn, obj, picture, 0xffffffff);

    FIELD(int32_t, FIELD(uint32_t, self, 0x38), picture * 4) = 0;

    obj = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), picture * 8 + 4);
    fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x38);
    CALL_THIS(fn, obj, &width, &height);

    top = FIELD(int32_t, self, 0x270);
    left = FIELD(int32_t, self, 0x26c);
    bottom = height + top;
    right = left + width;

    obj = FIELD(uint32_t, self, 0x9c);
    fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4);
    CALL_THIS(fn, obj, &mouse_x, &mouse_y);

    if (mouse_x > left && mouse_x < right && mouse_y > top && mouse_y < bottom) {
        obj = FIELD(uint32_t, self, 0x9c);
        fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x44);
        wheel = (int32_t)CALL_THIS(fn, obj);
        if (wheel > 0) {
            if (FIELD(uint8_t, self, 0x12c) != 0) {
                int32_t value = FIELD(int32_t, self, 0x144);
                int32_t limit = FIELD(int32_t, self, 0x148);
                FIELD(int32_t, self, 0x144) = value - (value > limit ? 1 : 0);
            }
        } else if (wheel < 0) {
            if (FIELD(uint8_t, self, 0x12c) != 0) {
                int32_t value = FIELD(int32_t, self, 0x144);
                int32_t limit = FIELD(int32_t, self, 0x14c);
                FIELD(int32_t, self, 0x144) = value + (value < limit ? 1 : 0);
            }
        }
    }

    scroll = self + 0xf0;
    {
        uint32_t first = FIELD(uint32_t, self, 0xdc8);
        int32_t count = 0;
        int needs_scroll = 0;
        if (first != 0) {
            count = (int32_t)(FIELD(uint32_t, self, 0xdcc) - first) >> 4;
            needs_scroll = ((uint32_t)count > 6);
        }
        if (!needs_scroll) {
            if (FIELD(uint8_t, self, 0x12c) != 0) {
                FIELD(uint8_t, scroll, 0x3c) = 0;
                FIELD(uint32_t, scroll, 0x34) = 0xffffffff;
            }
        } else {
            FIELD(uint32_t, scroll, 0x58) = 0;
            FIELD(int32_t, scroll, 0x5c) = count - 6;
        }
    }
    fn = FIELD(uint32_t, FIELD(uint32_t, scroll, 0), 0x34);
    return CALL_THIS(fn, scroll);
}
