#include "../decomp.h"

/* calls a two-argument method on the global object at Pointer_Object with values derived from this */
GAME_FN(0x440d40, THISCALL, uint32_t, sub_440d40, (uint8_t *self)) {
    int32_t v = (int32_t)FIELD(uint32_t, self, 0x30);
    int32_t a = (int32_t)FIELD(uint32_t, self, 0x1c);
    int32_t b = (int32_t)FIELD(uint32_t, self, 0x20);
    int32_t half = v / 2;
    return CALL(sub_47fcb0, GAME_VAR(uint32_t, Pointer_Object),
              (uint32_t)(a - 0x32),
              (uint32_t)(half + b - 0x19));
}
