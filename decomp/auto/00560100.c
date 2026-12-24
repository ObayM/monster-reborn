#include "../decomp.h"

/* resets via the object's vtable, then destroys and clears the vector at +0x60/+0x64 */
GAME_FN(0x560100, THISCALL, void, sub_560100, (uint32_t *self)) {
    uint32_t *vtbl = (uint32_t *)self[0];
    CALL_THIS(vtbl[5], self, 0x7fffffff);

    char *begin = (char *)FIELD(uint32_t, self, 0x60);
    char *end = (char *)FIELD(uint32_t, self, 0x64);
    for (char *p = begin; p != end; p += 8) {
        if (*(uint8_t *)p != 0) {
            uint32_t *obj = (uint32_t *)FIELD(uint32_t, p, 4);
            if (obj != NULL) {
                uint32_t *obj_vtbl = (uint32_t *)obj[0];
                CALL_THIS(obj_vtbl[0], obj, 1);
            }
        }
    }
    FIELD(uint32_t, self, 0x64) = (uint32_t)begin;
}
