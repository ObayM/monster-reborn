#include "../decomp.h"

/* returns whether the byte at offset 0x0c of the object at DuelTransition_Instance is nonzero */
GAME_FN(0x48d250, CDECLCALL, uint32_t, Spotlight_IsShown, (void)) {
    uint8_t *p = (uint8_t *)DuelTransition_Instance;
    return FIELD(uint8_t, p, 0x0c) != 0;
}
