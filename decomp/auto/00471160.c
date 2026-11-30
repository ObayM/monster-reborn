#include "../decomp.h"

/* hit test of a point (from a sub-object's vtable[1]) against two UI rectangles; returns 0, 1 or -1 */
GAME_FN(0x471160, THISCALL, int32_t, sub_471160, (uint8_t *self)) {
    int32_t x, y;
    int32_t a, b;
    void **obj = FIELD(void **, self, 0x9c);
    CALL_THIS(((uint32_t *)*obj)[1], obj, &x, &y);
    a = FIELD(int32_t, self, 0x26c);
    if (x > a + 0x3c && x < a + 0x120) {
        b = FIELD(int32_t, self, 0x270);
        if (y > b + 0x4c && y < b + 0xb2) {
            return 0;
        }
    }
    if (x > a + 0x3c && x < a + 0x199) {
        b = FIELD(int32_t, self, 0x270);
        if (y > b + 0xbf && y < b + 0xcd) {
            return 1;
        }
    }
    return -1;
}
