#include "../decomp.h"

/* constructor: sets vtable, clears field at 0x4 and a 0x80-dword zeroed array starting at 0x8 */
typedef struct ZeroedObj ZeroedObj;
struct ZeroedObj {
    void *vtbl;         /* 0x00 */
    uint32_t field4;    /* 0x04 */
    uint32_t data[128]; /* 0x08 */
};
_Static_assert(offsetof(ZeroedObj, field4) == 4 && offsetof(ZeroedObj, data) == 8, "ZeroedObj");

GAME_FN(0x548f70, THISCALL, ZeroedObj *, Buttons_Construct, (ZeroedObj *self)) {
    int i;
    self->vtbl = (void *)ADDR(Buttons_Vtable);
    self->field4 = 0;
    for (i = 0; i < 0x80; i++) {
        self->data[i] = 0;
    }
    return self;
}
