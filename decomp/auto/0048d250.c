#include "../decomp.h"

/* whether the transition is currently keeping something bright */
GAME_FN(0x48d250, CDECLCALL, uint32_t, Spotlight_IsShown, (void)) {
    return FIELD(uint8_t, (uint8_t *)DuelTransition_Instance, 0x0c) != 0;
}
