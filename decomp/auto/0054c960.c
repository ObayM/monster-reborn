#include "../decomp.h"

/* validates a subobject, may reinitialize it, and returns a pointer to the subobject at +0x14 */
GAME_FN(0x54c960, THISCALL, uint32_t, Movie_UpdateFrame, (uint8_t *self)) {
    if (*(uint8_t *)(self + 0x194) == 0)
        return 0;

    uint32_t vtbl = *(uint32_t *)self;
    uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + 0x1c), self);
    if ((r & 0xff) != 0) {
        uint32_t obj = *(uint32_t *)(self + 0x1b8);
        uint32_t impl = *(uint32_t *)obj;
        uint32_t fn = *(uint32_t *)(impl + 0x18);
        uint32_t rc = CALL_THIS(fn, impl, obj, 0, 0, 0, 0);
        if (rc == 0x40003) {
            uint32_t vtbl2 = *(uint32_t *)self;
            CALL_THIS(*(uint32_t *)(vtbl2 + 0x14), self);
        }
    }

    return (uint32_t)(self + 0x14);
}
