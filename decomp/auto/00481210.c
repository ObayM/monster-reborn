#include "../types/screen_object.h"

/* whether the buttons on screen are still busy */
GAME_FN(0x481210, CDECLCALL, uint32_t, PhaseButtons_IsCurrentBusy, (void)) {
    uint32_t is_active = VCALL((void *)Phase_Buttons, SCREEN_OBJECT_IS_ACTIVE);
    return (is_active & 0xff) == 1;
}
