#include "../decomp.h"

/* checks 6 timed entries against the current (a, b) clock pair; returns index of the first one in the 3..56 window, else -1 */
GAME_FN(0x4812e0, THISCALL, int32_t, PhaseButtons_HitTest, (void *self)) {
    int32_t a = 0, b = 0;
    uint32_t *vt = *(uint32_t **)self;
    if ((uint8_t)CALL_THIS(vt[1], self) != 0)
        return -1;
    void *obj = GAME_VAR(void *, ADDR(Mouse_Object));
    uint32_t *ovt = *(uint32_t **)obj;
    CALL_THIS(ovt[1], obj, &a, &b);
    int32_t *p = (int32_t *)(FIELD(uint32_t, self, 0xc0) + 4);
    a += *p / -1000;
    if (a < 0 || a >= 0x1d)
        return -1;
    for (int32_t i = 0; i < 6; i++) {
        int32_t d = b - (*p % 1000);
        if (d >= 3 && d < 0x39)
            return i;
        p += 2;
    }
    return -1;
}
