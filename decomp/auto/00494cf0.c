#include "../decomp.h"

/* vtable-driven sync: if the +0x20 check fails and flag at +0x34 is set, resync when the +0x30 value is within 100 of the child's +0x24 value */
GAME_FN(0x494cf0, THISCALL, uint32_t, sub_494cf0, (uint32_t *self)) {
    uint8_t c1 = (uint8_t)CALL_THIS(((uint32_t *)*self)[0x20 / 4], self);
    uint8_t flag = FIELD(uint8_t, self, 0x34);
    if (c1 != 0) {
        return flag;
    }
    if (flag == 0) {
        return 0;
    }
    int32_t a = (int32_t)CALL_THIS(((uint32_t *)*self)[0x30 / 4], self);
    uint32_t *obj = FIELD(uint32_t *, self, 8);
    int32_t b = (int32_t)CALL_THIS(((uint32_t *)*obj)[0x24 / 4], obj);
    int32_t d = a - b;
    if (d >= -100 && d <= 100) {
        CALL_THIS(((uint32_t *)*self)[0x14 / 4], self);
        obj = FIELD(uint32_t *, self, 8);
        CALL_THIS(((uint32_t *)*obj)[0x3c / 4], obj, a);
    }
    return FIELD(uint8_t, self, 0x34);
}
