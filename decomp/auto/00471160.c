#include "../decomp.h"

/* range test of the point written by sub-object vtable[1]; returns 0, 1 or -1 */
GAME_FN(0x471160, THISCALL, int32_t, sub_471160, (uint8_t *self)) {
    int32_t *pos = (int32_t *)((uint8_t *)guest_frame() + 0xc);
    void **obj = FIELD(void **, self, 0x9c);
    uint32_t fn = ((uint32_t *)*obj)[1];
    CALL_THIS(fn, obj, pos, pos + 1);

    int32_t x = pos[0];
    int32_t y = pos[1];
    int32_t a = FIELD(int32_t, self, 0x26c);

    if (x > (int32_t)((uint32_t)a + 0x3c) && x < (int32_t)((uint32_t)a + 0x120)) {
        int32_t b = FIELD(int32_t, self, 0x270);
        if (y > (int32_t)((uint32_t)b + 0x4c) && y < (int32_t)((uint32_t)b + 0xb2))
            return 0;
    }
    if (x > (int32_t)((uint32_t)a + 0x3c) && x < (int32_t)((uint32_t)a + 0x199)) {
        int32_t b = FIELD(int32_t, self, 0x270);
        if (y > (int32_t)((uint32_t)b + 0xbf) && y < (int32_t)((uint32_t)b + 0xcd))
            return 1;
    }
    return -1;
}
