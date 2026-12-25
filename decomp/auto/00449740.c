#include "../decomp.h"

/* sets a mode/index field; when it changes, resets related state and notifies */
GAME_FN(0x449740, THISCALL, void, FieldView_SetTerrain, (uint32_t self, uint32_t value)) {
    if (FIELD(uint32_t, self, 0x1c) != value) {
        FIELD(uint32_t, self, 0x1c) = value;
        FIELD(uint32_t, self, 0x10) = 0;
        FIELD(uint32_t, self, 0x154) = value;
        FIELD(uint32_t, self, 0x150) = 0;
        FIELD(uint8_t, self, 0x144) = 1;
        CALL(Sound_Play, 0x10000012, 0);
    }
}
