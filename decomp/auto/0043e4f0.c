#include "../decomp.h"

/* destructor for an object holding a shared-reference link and releasing a global reference count */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;      /* 0x00 */
    uint32_t *obj;    /* 0x04 */
    SharedRef *next;  /* 0x08 */
    SharedRef *prev;  /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

typedef struct GameObj GameObj;
struct GameObj {
    void **vtbl;   /* 0x00 */
    SharedRef ref; /* 0x04 */
};
_Static_assert(offsetof(GameObj, ref) == 4, "GameObj");

GAME_FN(0x43e4f0, THISCALL, void, DialogButton_Destruct, (GameObj *self)) {
    SharedRef *r = &self->ref;
    int32_t count;

    self->vtbl = (void **)ADDR(DialogButton_Vtable);
    count = GAME_VAR(int32_t, ADDR(DialogButton_PictureRefs)) - 1;
    GAME_VAR(int32_t, ADDR(DialogButton_PictureRefs)) = count;
    if (count == 0) {
        void *g = GAME_VAR(void *, ADDR(DialogButton_Pictures));
        if (g != NULL) {
            uint32_t *vt = *(uint32_t **)g;
            CALL_THIS(vt[0x34 / 4], g, 1);
            GAME_VAR(void *, ADDR(DialogButton_Pictures)) = NULL;
        }
    }

    self->vtbl = (void **)ADDR(Control_Vtable);
    r->vtbl = (void **)ADDR(SharedRef_MouseVtable);

    if (r->next != NULL) {
        if (r->next == r) {
            uint32_t *obj = r->obj;
            if (obj != NULL) {
                uint32_t *vt = *(uint32_t **)obj;
                CALL_THIS(vt[0x24 / 4], obj, 1);
            }
        } else {
            /* aligned(1): the links are re-read even if the first store clips them */
            typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;
            FIELD(link_t, r->next, 0xc) = FIELD(link_t, r, 0xc);
            FIELD(link_t, FIELD(link_t, r, 0xc), 0x8) = FIELD(link_t, r, 0x8);
        }
        r->prev = NULL;
        r->next = NULL;
    }
    r->obj = NULL;
    r->vtbl = (void **)ADDR(SharedRef_BaseVtable);
}
