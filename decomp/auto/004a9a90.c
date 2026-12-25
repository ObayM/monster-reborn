#include "../decomp.h"

/* clears shared-list links and resets virtual bases during destruction */
typedef struct Obj_4a9a90 Obj_4a9a90;
struct Obj_4a9a90 {
    void *vtbl;      /* 0x00 */
    uint32_t f04;    /* 0x04 */
    uint32_t pad08;  /* 0x08 */
    uint32_t f0c;    /* 0x0c */
    Obj_4a9a90 *f10; /* 0x10 */
    Obj_4a9a90 *f14; /* 0x14 */
};
_Static_assert(offsetof(Obj_4a9a90, vtbl) == 0x00 &&
               offsetof(Obj_4a9a90, f04) == 0x04 &&
               offsetof(Obj_4a9a90, f0c) == 0x0c &&
               offsetof(Obj_4a9a90, f10) == 0x10 &&
               offsetof(Obj_4a9a90, f14) == 0x14, "Obj_4a9a90");

GAME_FN(0x4a9a90, THISCALL, void, ScoreArray_Destruct, (Obj_4a9a90 *self)) {
    self->vtbl = (void *)ADDR(ScoreArray_Vtable);
    if (self->f10 != NULL) {
        if (self->f10 == self) {
            CALL(Mem_Free, self->f04);
        } else {
            self->f10->f14 = self->f14;
            self->f14->f10 = self->f10;
        }
        self->f14 = NULL;
        self->f10 = NULL;
    }
    self->f04 = 0;
    self->f0c = 0;
    self->vtbl = (void *)ADDR(PacketBase_Vtable);
}
