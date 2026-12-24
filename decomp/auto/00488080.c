#include "../decomp.h"

/* places a widget using the size reported by the object at this+0x48, centred on (this+0x1c, this+0x20) */
GAME_FN(0x488080, THISCALL, uint32_t, Widget_PlaceCentered_488080, (uint32_t self, uint32_t target)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t obj = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0x48), 8), self + 0x48);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x38), obj,
              (uint32_t)(frame + 0x0c), (uint32_t)(frame + 0x10));
    int32_t h = FIELD(int32_t, self, 0x30);
    int32_t y = FIELD(int32_t, self, 0x20) - (h / 2) + 6;
    int32_t w = *(int32_t *)(frame + 0x0c);
    int32_t x = FIELD(int32_t, self, 0x1c) - (w / 2);
    return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, target, 0), 8), target,
                     obj, (uint32_t)x, (uint32_t)y, 0, 0, 0);
}
