#include "../decomp.h"

/* CoCreateInstance a COM object into this+4, call vtable[0x48/4] on it; on success path releases the pointer by clearing it */
GAME_FN(0x4a6020, THISCALL, uint32_t, sub_4a6020_4a6020, (uint32_t self, uint32_t flag)) {
    uint32_t *ppv = (uint32_t *)(self + 4);
    uint32_t hr = CALL_STD(GAME_VAR(uint32_t, 0x5da338), 0x5ddc30, 0, 7, 0x5ddc20, ppv);
    if (hr == 0) {
        uint32_t *obj = (uint32_t *)*ppv;
        uint32_t r;
        if ((flag & 0xff) == 0) {
            r = CALL_STD(((uint32_t *)obj[0])[0x48 / 4], obj, 0);
        } else {
            r = CALL_STD(((uint32_t *)obj[0])[0x48 / 4], obj, 2);
            if (r == 0) {
                return 0;
            }
            obj = (uint32_t *)*ppv;
            r = CALL_STD(((uint32_t *)obj[0])[0x48 / 4], obj, 0);
        }
        if (r == 0) {
            return 0;
        }
    }
    *ppv = 0;
    return 1;
}
