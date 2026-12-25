#include "../decomp.h"

/* constructor of what 45d4f0's set at 5f3318 keeps a list of */
GAME_FN(0x45cf80, THISCALL, uint8_t *, ScreenObject_Construct, (uint8_t *self, uint32_t value)) {
    uint32_t place[2];
    uint8_t *key = self;
    FIELD(uint32_t, self, 0) = ADDR(ScreenObject_Vtable);
    FIELD(uint8_t, self, 4) = 1;
    FIELD(uint32_t, self, 8) = value;
    FIELD(uint32_t, self, 0xc) = 0;
    CALL(ObjectSet_Insert, 0x5f3318, place, &key);
    return self;
}
