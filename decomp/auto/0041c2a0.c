#include "../decomp.h"

typedef struct DRef DRef;
struct DRef {
    void **vtbl;    /* 0x00 */
    void **obj;     /* 0x04 */
    DRef *next;     /* 0x08 */
    DRef *prev;     /* 0x0c */
};
_Static_assert(offsetof(DRef, obj) == 4 && offsetof(DRef, next) == 8 && offsetof(DRef, prev) == 0xc, "DRef");

typedef struct DObj DObj;
struct DObj {
    void **vtbl;    /* 0x00 */
    DRef ref;       /* 0x04 */
};
_Static_assert(offsetof(DObj, ref) == 4, "DObj");

/* destructor: resets vtables and releases the shared reference held at +4 */
GAME_FN(0x41c2a0, THISCALL, void, SharedRefHolder_Dtor_41c2a0, (DObj *self)) {
    DRef *r = &self->ref;
    self->vtbl = (void **)0x5daa98;
    r->vtbl = (void **)0x5daa58;
    if (r->next) {
        if (r->next == r) {
            if (r->obj) {
                CALL_THIS(((uint32_t *)*r->obj)[0x24 / 4], r->obj, 1);
            }
        } else {
            r->next->prev = r->prev;
            r->prev->next = r->next;
        }
        r->prev = NULL;
        r->next = NULL;
    }
    r->obj = NULL;
    r->vtbl = (void **)0x5da448;
}
