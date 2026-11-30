#include "../decomp.h"

/* returns field at +0x08, advancing 4 bytes when the flag byte at +0x24 is set */
GAME_FN(0x542220, THISCALL, uint32_t, Obj_GetPtr_542220, (uint32_t *self)) {
    uint32_t v = *(uint32_t *)((char *)self + 8);
    if (*(char *)((char *)self + 0x24) != 0) {
        v += 4;
    }
    return v;
}
