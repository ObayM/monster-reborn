#include "../types/screen_object.h"

/* returns nonzero when the flag byte at offset 0x14 and the ScreenObject active flag are both set */
GAME_FN(0x483c40, THISCALL, uint32_t, DuelEndBanner_IsActive, (uint8_t *self)) {
    return FIELD(uint8_t, self, 0x14) != 0 && ((ScreenObject *)self)->active != 0;
}
