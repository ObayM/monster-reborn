#include "../decomp.h"

/* updates a timed state and invokes callbacks to release a slot and animate an entry */
GAME_FN(0x444490, THISCALL, uint32_t, sub_444490, (uint32_t *self, uint32_t *arg)) {
    uint32_t probe;
    int32_t ebx;
    uint32_t edi;

    if (FIELD(uint8_t, self, 0x14) != 0) {
        FIELD(uint32_t, self, 0x10) += 0x10;
    }

    ebx = (int32_t)(uint32_t)GAME_VAR(uint8_t, 0x5f3257 + (uint32_t)GAME_VAR(uint8_t, 0x5f325b)) - 1;
    probe = CALL_CDECL((uint32_t)0x5bdac0);
    if (probe != 0) {
        ebx = 3;
    }

    edi = 0x100u - FIELD(uint32_t, self, 0x10);
    if ((int32_t)edi <= 0 || ebx < 0) {
        FIELD(uint8_t, self, 0x4) = 0;
        return probe;
    }

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0xc);
    *slot = (uint32_t)ebx;

    void *obj = (void *)FIELD(uint32_t, self, 0x68);
    uint32_t *vt = *(uint32_t **)obj;
    CALL_THIS(vt[0], obj, slot);

    uint32_t localValue = *slot;

    uint8_t *obj18 = (uint8_t *)self + 0x18;
    uint32_t *vt18 = *(uint32_t **)obj18;
    CALL_THIS(vt18[2], obj18, localValue, 0xffffffffu);

    uint32_t *arr = (uint32_t *)FIELD(uint32_t, self, 0x40);
    uint32_t indexBefore = *slot;
    arr[indexBefore] = 0;

    uint32_t obj78 = FIELD(uint32_t, self, 0x78);
    uint32_t indexAfter = *slot;
    uint32_t *callArg = *(uint32_t **)((uint8_t *)guest_frame() + 0x14);
    uint32_t first = *(uint32_t *)(obj78 + indexAfter * 8 + 4);

    uint32_t *callVt = *(uint32_t **)callArg;
    return CALL_THIS(callVt[0x14], callArg, first, 0x190u, 0x12cu, 0u, edi);
}
