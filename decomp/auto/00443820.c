#include "../decomp.h"

/* If this->field_0c is non-null, call 0x401330 on it with the result of 0x494020 and return the result. */
GAME_FN(0x443820, THISCALL, uint32_t, sub_443820, (uint8_t *self)) {
    uint32_t obj = FIELD(uint32_t, self, 0xc);
    if (obj != 0) {
        uint32_t arg = CALL_CDECL(0x494020);
        return CALL_THIS(0x401330, (void *)obj, arg);
    }
    return 0;
}
