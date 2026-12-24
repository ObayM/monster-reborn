#include "../decomp.h"

/* releases an owned object (when flagged) and resets the vtable pointer / fields */
typedef struct ObjHolder ObjHolder;
struct ObjHolder {
    uint32_t vtbl;   /* 0x00 */
    uint32_t obj;    /* 0x04 */
    uint8_t  owned;  /* 0x08 */
};
_Static_assert(offsetof(ObjHolder, obj) == 4 && offsetof(ObjHolder, owned) == 8, "ObjHolder");

GAME_FN(0x543dc0, THISCALL, uint32_t, ObjHolder_Clear_543dc0, (ObjHolder *self)) {
    uint32_t eax = self->obj;
    self->vtbl = 0x5dc8a8;
    if (eax != 0 && self->owned != 0) {
        eax = CALL_CDECL(0x54a2d0, eax);
        self->owned = 0;
    }
    self->obj = 0;
    return eax;
}
