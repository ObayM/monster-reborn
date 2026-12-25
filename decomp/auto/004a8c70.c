#include "../decomp.h"

/* checks field 8; if set, runs 4a8a10, optionally one 4a8a70 call, then another, and returns 2 if 4a8be0 is non-zero, else 0 (returns 1 when field 8 is zero) */
GAME_FN(0x4a8c70, THISCALL, uint32_t, Display_ChangeMode, (uint8_t *self, uint32_t flag)) {
    if (FIELD(uint32_t, self, 8) == 0) {
        return 1;
    }
    CALL(Display_ReleaseSurfaces, self);
    if ((uint8_t)flag != 0) {
        CALL(Display_CreateSurfaces, self, FIELD(uint32_t, self, 0x10), FIELD(uint32_t, self, 0x14), 1, FIELD(uint32_t, self, 0x18));
    }
    CALL(Display_CreateSurfaces, self, FIELD(uint32_t, self, 0x10), FIELD(uint32_t, self, 0x14), 0, 0);
    uint32_t r = CALL(Display_FinishModeChange, self);
    return (r != 0) ? 2 : 0;
}
