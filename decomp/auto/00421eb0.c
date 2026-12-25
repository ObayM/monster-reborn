#include "../decomp.h"

/* shared reference that unlinks itself from a circular list; the last holder destroys the object */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;  /* 0x00 */
    uint32_t obj;   /* 0x04  object shared by references */
    uint32_t next;  /* 0x08  NULL when not shared */
    uint32_t prev;  /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 &&
               offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x421eb0, THISCALL, void, SharedRef_DestructLanGame, (SharedRef *self)) {
    self->vtbl = ADDR(SharedRef_LanGameVtable);
    uint32_t next = self->next;
    if (next != 0) {
        if (next == (uint32_t)self) {
            uint32_t obj = self->obj;
            if (obj != 0) {
                FIELD(uint32_t, (void *)obj, 0x14) = 0x5da90c;
                CALL(Font_Destruct, (void *)(obj + 0x94));
                CALL(Surface_Destruct, (void *)(obj + 0x14));
                uint32_t r = FIELD(uint32_t, (void *)obj, 0x8);
                if (r != 0) {
                    uint8_t *p = (uint8_t *)(r - 1);
                    uint8_t al = *p;
                    if (al == 0 || al == 0xff) {
                        CALL(Mem_Free, p);
                    } else {
                        *p = (uint8_t)(al - 1);
                    }
                }
                FIELD(uint32_t, (void *)obj, 0x8) = 0;
                FIELD(uint32_t, (void *)obj, 0xc) = 0;
                FIELD(uint32_t, (void *)obj, 0x10) = 0;
                CALL(Mem_Free, (void *)obj);
            }
        } else {
            uint32_t prev = self->prev;
            FIELD(uint32_t, (void *)next, 0xc) = prev;
            uint32_t prev2 = self->prev;
            uint32_t next2 = self->next;
            FIELD(uint32_t, (void *)prev2, 0x8) = next2;
        }
        self->prev = 0;
        self->next = 0;
        self->obj = 0;
        self->vtbl = ADDR(SharedRef_BaseVtable);
        return;
    }
    self->obj = 0;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
