#include "../decomp.h"

/* sets a byte at this-0x57 under a global lock and forwards the value to the object at this-0x3c via vtable slot 7 */
GAME_FN(0x491040, THISCALL, uint32_t, sub_491040, (uint32_t self, uint32_t value)) {
    uint32_t obj;
    CALL(CriticalSection_Enter, 0x5f3458);
    FIELD(uint8_t, self, -0x57) = (uint8_t)value;
    obj = FIELD(uint32_t, self, -0x3c);
    if (obj != 0) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x1c), obj, value);
    }
    return CALL(CriticalSection_Leave, 0x5f3458);
}
