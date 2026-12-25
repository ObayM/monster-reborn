#include "../decomp.h"

/* returns cached value at +0x38, fetching it through the object at +4 (vtable slot 0x44, stdcall) if not yet loaded */
GAME_FN(0x4ab990, THISCALL, uint32_t, Surface_GetDC, (uint32_t *self)) {
    uint32_t *obj;
    if (FIELD(uint32_t, self, 0x34) != 0) {
        return FIELD(uint32_t, self, 0x38);
    }
    if (FIELD(uint32_t, self, 0x38) != 0) {
        return 0;
    }
    obj = FIELD(uint32_t *, self, 0x4);
    if (obj == NULL) {
        return 0;
    }
    if (CALL_STD(((uint32_t *)*obj)[0x44 / 4], obj, (uint8_t *)self + 0x38) != 0) {
        return 0;
    }
    return FIELD(uint32_t, self, 0x38);
}
