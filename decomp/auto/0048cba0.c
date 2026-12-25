#include "../types/tutorial.h"

/* returns 1 if the low byte of slide is nonzero, else 0 */
GAME_FN(0x48cba0, THISCALL, uint32_t, TutorialBustUp_IsShown, (TutorialBustUp *self)) {
    return FIELD(uint8_t, self, 0x14) != 0;
}
