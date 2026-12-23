#include "../decomp.h"

/* calls method at 0x48ec60 on global 0x5f3438 with two dummy byte outputs */
GAME_FN(0x48e930, CDECLCALL, uint32_t, sub_48e930, (void)) {
    return CALL_THIS(0x48ec60, (void *)0x5f3438, &ORIG_STACK(uint8_t, 3), &ORIG_STACK(uint8_t, 2));
}
