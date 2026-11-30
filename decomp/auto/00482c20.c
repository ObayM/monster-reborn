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

GAME_FN(0x482c20, THISCALL, void, SharedStr_Dtor_482c20, (SharedStrObj *self)) {
    SharedStrObj *n = self->next;
    FIELD(uint32_t, self, 0) = 0x5dbb3c;
    if (n == NULL) {
        self->obj = NULL;
        FIELD(uint32_t, self, 0) = 0x5da448;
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
                    CALL_CDECL(0x54a2d0, p);
                } else {
                    *p = (uint8_t)(c - 1);
                }
            }
            o[2] = 0;
            o[3] = 0;
            o[4] = 0;
            CALL_CDECL(0x54a2d0, o);
        }
    } else {
        n->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
    FIELD(uint32_t, self, 0) = 0x5da448;
}
