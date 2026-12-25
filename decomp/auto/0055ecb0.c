#include "../decomp.h"

GAME_FN(0x55ecb0, THISCALL, uint32_t, Sound_TickDelay, (uint8_t *self)) {
    uint32_t count = FIELD(uint32_t, self, 0x18);
    uint32_t obj, fn;
    uint8_t flag;
    if (count == 0) return 0;
    count -= 1;
    FIELD(uint32_t, self, 0x18) = count;
    if (count != 0) return 0;
    flag = FIELD(uint8_t, self, 0x1c);
    obj = FIELD(uint32_t, self, 0x04);
    fn = *(uint32_t *)(*(uint32_t *)obj + 0x30);
    if (flag != 0)
        return CALL_STD(fn, obj, 0, 0, 1);
    return CALL_STD(fn, obj, 0, 0, 0);
}
