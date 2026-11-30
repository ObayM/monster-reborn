#include "../decomp.h"

/* clears a flag at 0x5c8 then calls vtable slot 1 on each of the child objects in the array at 0x8 */
GAME_FN(0x566360, THISCALL, void, sub_566360_566360, (uint8_t *self)) {
    int32_t i = 0;
    FIELD(uint8_t, self, 0x5c8) = 0;
    if (0 < FIELD(int32_t, self, 4)) {
        uint32_t *p = (uint32_t *)(self + 8);
        do {
            void *obj = (void *)*p;
            uint32_t *vtbl = *(uint32_t **)obj;
            CALL_THIS(vtbl[1], obj);
            i++;
            p++;
        } while (i < FIELD(int32_t, self, 4));
    }
}
