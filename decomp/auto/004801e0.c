#include "../decomp.h"

/* calls inner object's virtual method at offset 0x38 and returns first result */
GAME_FN(0x4801e0, THISCALL, uint32_t, sub_4801e0, (void *self)) {
    void *inner = FIELD(void *, self, 4);
    uint32_t val[2];
    uint32_t fn = FIELD(uint32_t, *(void **)inner, 0x38);
    CALL_THIS(fn, inner, &val[1], &val[0]);
    return val[0];
}
