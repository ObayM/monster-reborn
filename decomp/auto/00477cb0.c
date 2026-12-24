#include "../decomp.h"

/* releases the owned object (when flagged) and resets this object's vtable */
typedef struct Obj477cb0 Obj477cb0;
struct Obj477cb0 {
    uint32_t vtbl;     /* 0x00 */
    uint32_t obj;      /* 0x04 */
    uint8_t  owns;     /* 0x08 */
};
_Static_assert(offsetof(Obj477cb0, obj) == 4 && offsetof(Obj477cb0, owns) == 8, "Obj477cb0");

GAME_FN(0x477cb0, THISCALL, void, Obj477cb0_Cleanup_477cb0, (Obj477cb0 *self)) {
    uint32_t obj = self->obj;
    self->vtbl = 0x5db838;
    if (obj != 0 && self->owns != 0) {
        CALL_CDECL(0x54a2d0, obj);
        self->owns = 0;
    }
    self->obj = 0;
}
