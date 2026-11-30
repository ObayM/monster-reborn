#include "../decomp.h"

/* resets a flag byte and signals the event stored at offset 0xc */
GAME_FN(0x565070, THISCALL, uint32_t, sub_565070, (char *self)) {
    self[5] = 0;
    return CALL_STD(GAME_VAR(uint32_t, 0x5da1c4), *(uint32_t *)(self + 0xc));
}
