#include "../decomp.h"

/* releases the two owned sub-objects at +4 and +8 via vtable slot 2, clearing each pointer */
GAME_FN(0x4a6450, THISCALL, uint32_t, Owner_ReleaseChildren_4a6450, (void *self)) {
    uint32_t *obj = FIELD(uint32_t *, self, 4);
    if (obj != NULL) {
        CALL_STD(((uint32_t *)*obj)[2], obj);
        FIELD(uint32_t, self, 4) = 0;
    }
    obj = FIELD(uint32_t *, self, 8);
    if (obj != NULL) {
        CALL_STD(((uint32_t *)*obj)[2], obj);
        FIELD(uint32_t, self, 8) = 0;
    }
    return 0;
}
