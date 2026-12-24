#include "../decomp.h"

/* clears a flag at global+0x5c8, calls sub_566450(0x15), then restores the flag */
GAME_FN(0x479b30, CDECLCALL, uint32_t, sub_479b30_479b30, (void)) {
    uint8_t *esi = (uint8_t *)GAME_VAR(uint32_t, 0x5f33bc);
    uint8_t old = esi[0x5c8];
    esi[0x5c8] = 0;
    uint32_t r = CALL_THIS(0x566450, esi, 0x15);
    esi[0x5c8] = old;
    return r & 0xff;
}
