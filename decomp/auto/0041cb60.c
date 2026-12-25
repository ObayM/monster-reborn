#include "../decomp.h"

typedef struct Obj41cb60 Obj41cb60;
struct Obj41cb60 {
    uint32_t vtbl;          /* 0x00 */
    void **field_4;         /* 0x04 */
    Obj41cb60 *field_8;     /* 0x08 */
    Obj41cb60 *field_c;     /* 0x0c */
};
_Static_assert(offsetof(Obj41cb60, vtbl) == 0 && offsetof(Obj41cb60, field_4) == 4 &&
               offsetof(Obj41cb60, field_8) == 8 && offsetof(Obj41cb60, field_c) == 0xc, "Obj41cb60");

/* Tears down a shared-reference object and resets its vtable to the base destructor */
GAME_FN(0x41cb60, THISCALL, void, SharedRef_DestructMouse, (Obj41cb60 *self)) {
    self->vtbl = ADDR(SharedRef_MouseVtable);
    if (self->field_8 != 0) {
        if (self->field_8 == self) {
            if (self->field_4 != 0) {
                uint32_t vtbl = *(uint32_t *)self->field_4;
                CALL_THIS(*(uint32_t *)(vtbl + 0x24), self->field_4, 1);
            }
        } else {
            Obj41cb60 *n = self->field_8;
            Obj41cb60 *p = self->field_c;
            n->field_c = p;
            p = self->field_c;
            n = self->field_8;
            p->field_8 = n;
        }
        self->field_c = 0;
        self->field_8 = 0;
    }
    self->field_4 = 0;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
