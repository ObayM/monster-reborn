#include "../decomp.h"

/* draws/places a widget using the size reported by the object at this+0x48, centred on (this+0x1c, this+0x20) */
GAME_FN(0x488080, THISCALL, uint32_t, sub_488080_488080, (uint32_t self, uint32_t target)) {
    uint32_t obj = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0x48), 8), self + 0x48);
    int32_t size[2];
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x38), obj, (uint32_t)&size[0], (uint32_t)&size[1]);
    int32_t h = FIELD(int32_t, self, 0x30);
    int32_t y = FIELD(int32_t, self, 0x20) - (h / 2) + 6;
    int32_t x = FIELD(int32_t, self, 0x1c) - (size[0] / 2);
    return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, target, 0), 8), target, obj, x, y, 0, 0, 0);
}
