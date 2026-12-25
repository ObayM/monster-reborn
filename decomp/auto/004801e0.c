#include "../decomp.h"

/* calls the inner object's virtual method (offset 0x38) with two stack-slot pointers and returns the first slot */
GAME_FN(0x4801e0, THISCALL, uint32_t, NumberFont_GetHeight, (void *self)) {
    void *inner = FIELD(void *, self, 4);
    uint32_t val[2] = {0, 0};
    uint32_t fn = FIELD(uint32_t, *(void **)inner, 0x38);
    CALL_THIS(fn, inner, &val[1], &val[0]);
    return val[0];
}
