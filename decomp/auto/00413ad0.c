#include "../decomp.h"

/* resets fields in the object at 0x5f2fc4 */
GAME_FN(0x413ad0, THISCALL, void, sub_413ad0, (void *self)) {
    void *obj = GAME_VAR(void *, 0x5f2fc4);
    FIELD(uint32_t, obj, 0x10) = 1;
    FIELD(uint32_t, obj, 0x14) = 0;
    FIELD(uint32_t, obj, 0x24) = 0xffffffff;
    FIELD(uint32_t, obj, 0x1c) = 0xffffffff;
}
