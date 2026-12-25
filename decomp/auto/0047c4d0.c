#include "../decomp.h"

/* clamps a negative value at offset 0x24 to 0 */
GAME_FN(0x47c4d0, THISCALL, void, LifeDisplay_SetLife, (void *self, uint32_t param)) {
    uint32_t mask = (uint32_t)((int32_t)param < 0) - 1;
    FIELD(uint32_t, self, 0x24) = mask & param;
}
