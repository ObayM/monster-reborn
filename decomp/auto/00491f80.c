#include "../decomp.h"

/* scales a 64-bit reading from a virtual method by object state and rounds up to a 16-bit unit */
GAME_FN(0x491f80, THISCALL, uint32_t, CalcScaledValue_491f80, (uint8_t *self)) {
    uint32_t obj = *(uint32_t *)(self - 0x20);
    uint32_t fn;
    int32_t hr;
    uint32_t u, m, r;
    uint8_t *slot;
    uint64_t local64;
    int64_t q;

    if (obj == 0) {
        return 0;
    }
    slot = (uint8_t *)guest_frame() + 4; /* 8-byte buffer at [esp+8]..[esp+15] after sub esp,8; push ebx */
    fn = *(uint32_t *)(*(uint32_t *)obj + 0x24);
    hr = (int32_t)CALL_STD(fn, obj, (uint32_t)slot);
    if (hr < 0) {
        return 0;
    }

    u = (uint32_t)*(uint16_t *)(self - 0x2c);
    m = (uint32_t)(*(int32_t *)(self - 0x34)) * u;
    local64 = ((uint64_t)*(uint32_t *)(slot + 4) << 32) | (uint64_t)*(uint32_t *)slot;
    q = (int64_t)((uint64_t)m * local64);
    q = q / 1000;
    q = q / 1000;
    q = q / 10;
    r = (uint32_t)q;
    if (u != 0) {
        r = (r + u - 1) & ~(u - 1);
    }
    return r;
}
