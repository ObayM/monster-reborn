#include "../decomp.h"

/* destructor for a shared-ref object: releases the shared string buffer when last owner, resets vtable */
typedef struct SharedStrObj SharedStrObj;
struct SharedStrObj {
    void **vtbl;            /* 0x00 */
    uint32_t *obj;          /* 0x04 */
    SharedStrObj *next;     /* 0x08 */
    SharedStrObj *prev;     /* 0x0c */
};
_Static_assert(offsetof(SharedStrObj, obj) == 4 && offsetof(SharedStrObj, next) == 8 && offsetof(SharedStrObj, prev) == 0xc, "SharedStrObj");

GAME_FN(0x482c20, THISCALL, void, SharedRef_DestructKey, (SharedStrObj *self)) {
    SharedStrObj *n = self->next;
    FIELD(uint32_t, self, 0) = STR(0x5dbb3c, "@-H");
    if (n == NULL) {
        self->obj = NULL;
        FIELD(uint32_t, self, 0) = ADDR(SharedRef_BaseVtable);
        return;
    }
    if (n == self) {
        uint32_t *o = self->obj;
        if (o != NULL) {
            uint32_t buf = o[2];
            if (buf != 0) {
                uint8_t *p = (uint8_t *)(buf - 1);
                uint8_t c = *p;
                if (c == 0 || c == 0xff) {
                    CALL(Mem_Free, p);
                } else {
                    *p = (uint8_t)(c - 1);
                }
            }
            o[2] = 0;
            o[3] = 0;
            o[4] = 0;
            CALL(Mem_Free, o);
        }
    } else {
        n->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
    FIELD(uint32_t, self, 0) = ADDR(SharedRef_BaseVtable);
}
