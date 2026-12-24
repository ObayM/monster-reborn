#include "../decomp.h"

typedef struct RefObj RefObj;
struct RefObj {
    uint32_t vtbl;     /* 0x00 */
    uint32_t field_04; /* 0x04 */
    uint32_t field_08; /* 0x08 */
    uint32_t refptr;   /* 0x0c */
    uint32_t field_10; /* 0x10 */
    uint32_t field_14; /* 0x14 */
};
_Static_assert(offsetof(RefObj, vtbl) == 0x00 &&
               offsetof(RefObj, refptr) == 0x0c &&
               offsetof(RefObj, field_10) == 0x10 &&
               offsetof(RefObj, field_14) == 0x14, "RefObj");

/* destructor/cleanup: reset vtable, release refcounted object, clear fields */
GAME_FN(0x48e780, THISCALL, void, RefObj_Cleanup_48e780, (RefObj *self)) {
    self->vtbl = 0x5dbdf4;
    CALL_THIS(0x48e890, self);
    if (self->refptr != 0) {
        uint8_t *p = (uint8_t *)self->refptr - 1;
        uint8_t c = *p;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }
    self->refptr = 0;
    self->field_10 = 0;
    self->field_14 = 0;
}
