#include "../decomp.h"

/* returns the object's data pointer at offset 4, falling back to a global default when NULL */
GAME_FN(0x44e050, THISCALL, uint32_t, SharedRef_GetNameText, (int this)) {
    uint32_t p = *(uint32_t *)(this + 4);
    if (p == 0) {
        p = ADDR(String_Empty);
    }
    return p;
}
