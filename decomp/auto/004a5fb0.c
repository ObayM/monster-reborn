#include "../decomp.h"

/* constructor: sets vtable, then either clears field 4 or initializes via DirectDraw_Create depending on Com_InitThread */
typedef struct Obj_4a5fb0 Obj_4a5fb0;
struct Obj_4a5fb0 {
    void **vtbl;    /* 0x00 */
    uint32_t field4; /* 0x04 */
};
_Static_assert(offsetof(Obj_4a5fb0, field4) == 4, "Obj_4a5fb0");

GAME_FN(0x4a5fb0, THISCALL, Obj_4a5fb0 *, DirectDraw_Construct, (Obj_4a5fb0 *self, uint32_t arg)) {
    self->vtbl = (void **)ADDR(DirectDraw_Vtable);
    if (CALL(Com_InitThread) != 0) {
        self->field4 = 0;
        return self;
    }
    CALL(DirectDraw_Create, self, arg);
    return self;
}
