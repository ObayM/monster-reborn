#include "../decomp.h"

/* centers the object's rect (fields 0x18/0x20) around a point, using the stored sizes */
GAME_FN(0x43bc40, THISCALL, void, ScrollBar_CenterAt, (uint8_t *self, int32_t param_2, int32_t param_3)) {
    int32_t w = FIELD(int32_t, self, 0x44);
    int32_t off = FIELD(int32_t, self, 0x4c);
    int32_t h = FIELD(int32_t, self, 0x40);
    uint32_t sum = (uint32_t)off + (uint32_t)w * 2u;
    int32_t half_w = (int32_t)sum / 2;
    FIELD(int32_t, self, 0x18) = (int32_t)((uint32_t)param_2 - (uint32_t)half_w);
    FIELD(int32_t, self, 0x20) = (int32_t)((uint32_t)param_3 - (uint32_t)(h / 2));
}
