#include "../decomp.h"

/* stores a byte into field 0x1c and returns 0 */
GAME_FN(0x55ef30, THISCALL, uint32_t, Sound_SetLooping, (uint32_t self, uint32_t value)) {
    FIELD(uint8_t, self, 0x1c) = (uint8_t)value;
    return 0;
}
