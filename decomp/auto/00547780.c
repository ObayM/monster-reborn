#include "../decomp.h"

/* constructor: sets vtable, clears field at 0x4 and a 0x80-dword array starting at 0x8 */
typedef struct Obj547780 {
    void *vtbl;         /* 0x00 */
    uint32_t f4;        /* 0x04 */
    uint32_t data[0x80];/* 0x08 */
} Obj547780;
_Static_assert(offsetof(Obj547780, f4) == 4 && offsetof(Obj547780, data) == 8, "Obj547780");

GAME_FN(0x547780, THISCALL, Obj547780 *, PadDevice_Construct, (Obj547780 *self)) {
    int i;
    self->vtbl = (void *)ADDR(PadDevice_Vtable);
    self->f4 = 0;
    for (i = 0; i < 0x80; i++) {
        self->data[i] = 0;
    }
    return self;
}
