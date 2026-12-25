#include "../decomp.h"

typedef struct Obj494880 Obj494880;
struct Obj494880 {
    uint32_t *vtbl; /* 0x00 */
};
_Static_assert(offsetof(Obj494880, vtbl) == 0, "Obj494880");

/* resets the object to its base vtable, and if the low flag bit is set, deletes it */
GAME_FN(0x494880, THISCALL, Obj494880 *, MusicPlayer_DeleteBase, (Obj494880 *self, uint32_t flags)) {
    self->vtbl = (uint32_t *)ADDR(MovieBase_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}
