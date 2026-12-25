#include "../decomp.h"

/* returns the object's data pointer at offset 4, falling back to a global default when NULL */
GAME_FN(0x5c6062, THISCALL, uint32_t, Object_GetData_5c6062, (int this)) {
    uint32_t p = *(uint32_t *)(this + 4);
    if (p == 0) {
        p = STR(0x5ddd98, "Unknown exception");
    }
    return p;
}
