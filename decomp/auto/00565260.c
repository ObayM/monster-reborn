#include "../decomp.h"

/* calls object 0xa53718's two-byte output routine and returns its result */
GAME_FN(0x565260, CDECLCALL, uint32_t, sub_565260, (void)) {
    return CALL_THIS(0x565450, (void *)0xa53718, &ORIG_STACK(uint8_t, 3), &ORIG_STACK(uint8_t, 2));
}
