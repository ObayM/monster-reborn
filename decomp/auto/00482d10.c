#include "../decomp.h"

typedef struct StrmObj {
    void *vtbl;        /* 0x00 */
    uint32_t ptr;      /* 0x04 */
    uint8_t owns;      /* 0x08 */
} StrmObj;
_Static_assert(offsetof(StrmObj, vtbl) == 0 && offsetof(StrmObj, ptr) == 4 && offsetof(StrmObj, owns) == 8, "StrmObj");

GAME_FN(0x482d10, THISCALL, void, StrmObj_Dtor_482d10, (StrmObj *self)) {
    uint32_t p = self->ptr;
    self->vtbl = (void *)0x5dbb44;
    if (p != 0 && self->owns != 0) {
        CALL_CDECL(0x54a2d0, p);
        self->owns = 0;
    }
    self->ptr = 0;
}
