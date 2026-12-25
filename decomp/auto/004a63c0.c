#include "../decomp.h"

/* constructor: sets vtable, clears fields, sets flag byte based on result of Com_InitThread, then calls init 0x4a6480 */
typedef struct Obj_4a63c0 Obj_4a63c0;
struct Obj_4a63c0 {
    void *vtbl;      /* 0x00 */
    uint32_t f4;     /* 0x04 */
    uint32_t f8;     /* 0x08 */
    uint8_t flag;    /* 0x0c */
};
_Static_assert(offsetof(Obj_4a63c0, f4) == 4 && offsetof(Obj_4a63c0, f8) == 8 && offsetof(Obj_4a63c0, flag) == 0xc, "Obj_4a63c0");

GAME_FN(0x4a63c0, THISCALL, Obj_4a63c0 *, sub_4a63c0, (Obj_4a63c0 *self)) {
    self->vtbl = (void *)0x5dc6a4;
    self->f4 = 0;
    self->f8 = 0;
    if (CALL(Com_InitThread) != 0) {
        self->flag = 0;
        CALL(sub_4a6480, self);
        return self;
    }
    self->flag = 1;
    CALL(sub_4a6480, self);
    return self;
}
