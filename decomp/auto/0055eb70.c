#include "../decomp.h"

/* runs a timed frame sequence on this object using a stack timer and a companion COM-style interface */
GAME_FN(0x55eb70, THISCALL, uint32_t, sub_55eb70_55eb70, (uint32_t *self))
{
    uint32_t r;
    int32_t duration;
    int32_t step;
    int32_t elapsed;
    uint32_t other;
    uint32_t other_vt;
    uint8_t *timer;

    r = CALL_THIS(*(uint32_t *)(*(uint32_t **)self + 7), self);
    if ((r & 0xffu) == 0)
        return 0;

    duration = (int32_t)CALL_THIS(*(uint32_t *)(*(uint32_t **)self + 14), self);
    step = (int32_t)((uint32_t)duration + 10000u) / 25;

    timer = (uint8_t *)guest_frame() + 4;

    CALL_THIS(0x565320, timer);
    CALL_THIS(0x565420, timer);

    elapsed = 0;
    do {
        CALL_THIS(*(uint32_t *)(*(uint32_t **)self + 13), self,
                  (uint32_t)duration - (uint32_t)elapsed * (uint32_t)step);
        elapsed = (int32_t)CALL_THIS(0x5653e0, timer);
    } while (elapsed < 25);

    CALL_THIS(*(uint32_t *)(*(uint32_t **)self + 13), self, 0xffffd8f0u);

    other = *(uint32_t *)((uint8_t *)self + 4);
    other_vt = *(uint32_t *)other;
    CALL_THIS(*(uint32_t *)(other_vt + 0x48), other_vt, other);

    CALL_THIS(*(uint32_t *)(*(uint32_t **)self + 13), self, (uint32_t)duration);

    other = *(uint32_t *)((uint8_t *)self + 4);
    other_vt = *(uint32_t *)other;
    CALL_STD(*(uint32_t *)(other_vt + 0x34), other, 0);

    CALL_THIS(0x565380, timer);
    return 0;
}
