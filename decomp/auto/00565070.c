#include "../decomp.h"

/* resets a flag byte and signals the event stored at offset 0xc */
GAME_FN(0x565070, THISCALL, uint32_t, sub_565070, (char *self)) {
    self[5] = 0;
    return WIN32(SetEvent, *(uint32_t *)(self + 0xc));
}
