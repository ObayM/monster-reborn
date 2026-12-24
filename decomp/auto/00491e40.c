#include "../decomp.h"

/* Calls a COM-style interface method to obtain an 8-byte value and returns value / 10000 */
GAME_FN(0x491e40, THISCALL, uint32_t, sub_491e40, (uint32_t self)) {
    uint32_t base = self - *(uint32_t *)(uintptr_t)(self - 4);
    uint32_t obj = *(uint32_t *)(uintptr_t)(base - 0x20);
    uint32_t *buf = (uint32_t *)((uint8_t *)guest_frame() + 0x0);

    if (obj == 0) {
        return 0;
    }

    uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
    uint32_t fn = *(uint32_t *)(uintptr_t)(vtbl + 0x24);
    int32_t hr = (int32_t)CALL_STD(fn, obj, (uint32_t)(uintptr_t)buf);
    if (hr < 0) {
        return 0;
    }

    return CALL_STD(0x5c5000, buf[0], buf[1], 0x2710, 0);
}
