#include "../decomp.h"

/* closes the handle stored 0x38 bytes before this and clears its "open" flag */
GAME_FN(0x4934a0, THISCALL, uint32_t, HandleSlot_Close_4934a0, (void *self)) {
    char *p = (char *)self;
    uint32_t r;

    if (p[-0x38] == 0) {
        return 0;
    }
    r = CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), *(uint32_t *)(p - 0x34));
    p[-0x38] = 0;
    return (r & ~0xffu) | 1u;
}
