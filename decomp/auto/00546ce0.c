#include "../decomp.h"

/* resets vtable pointer, then frees the owned sub-object if the flag at +4 is set */
GAME_FN(0x546ce0, THISCALL, void, sub_546ce0, (uint8_t *self)) {
    *(uint32_t *)self = 0x5dc8e0;
    if (self[4] != 0) {
        CALL_CDECL(0x54a2d0, *(uint32_t *)(self + 8));
    }
}
