#include "../decomp.h"

/* returns the object's data pointer at offset 0x10, falling back to a global default when NULL */
GAME_FN(0x5c1b94, THISCALL, uint32_t, Object_GetData_5c1b94, (int this)) {
    uint32_t p = *(uint32_t *)(this + 0x10);
    if (p == 0) {
        p = ADDR(String_Empty);
    }
    return p;
}
