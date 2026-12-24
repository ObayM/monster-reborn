#include "../decomp.h"

/* resets the vtable and releases a flagged resource held by the object */
typedef struct Obj_477700 Obj_477700;
struct Obj_477700 {
    void *vtbl;      /* 0x00 */
    void *resource;  /* 0x04 */
    uint8_t owned;   /* 0x08 */
};

GAME_FN(0x477700, THISCALL, uint32_t, sub_477700, (Obj_477700 *self)) {
    uint32_t resource = (uint32_t)self->resource;
    uint32_t result = resource;

    self->vtbl = (void *)0x5db83c;

    if (resource != 0) {
        if (self->owned != 0) {
            result = CALL_CDECL(0x54a2d0, resource);
            self->owned = 0;
        }
    }
    self->resource = (void *)0;
    return result;
}
