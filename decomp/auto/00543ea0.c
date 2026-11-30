#include "../decomp.h"

/* shared-pointer style release: object at +4 is destroyed and freed when last member of circular list */
typedef struct SharedPtr543ea0 SharedPtr543ea0;
struct SharedPtr543ea0 {
    void *obj;                  /* 0x04 is below; vtbl/unused at 0x00 */
};

typedef struct SharedRef_543ea0 SharedRef_543ea0;
struct SharedRef_543ea0 {
    uint32_t unused0;           /* 0x00 */
    void *obj;                  /* 0x04 */
    SharedRef_543ea0 *next;     /* 0x08 */
    SharedRef_543ea0 *prev;     /* 0x0c */
};
_Static_assert(offsetof(SharedRef_543ea0, obj) == 4 && offsetof(SharedRef_543ea0, next) == 8 && offsetof(SharedRef_543ea0, prev) == 0xc, "SharedRef_543ea0");

GAME_FN(0x543ea0, THISCALL, void, SharedRef_Release_543ea0, (SharedRef_543ea0 *self)) {
    SharedRef_543ea0 *n = self->next;
    if (n == NULL) {
        self->obj = NULL;
        return;
    }
    if (n == self) {
        void *o = self->obj;
        if (o != NULL) {
            CALL_THIS(0x543f00, o);
            CALL_CDECL(0x54a2d0, o);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            return;
        }
    } else {
        n->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
}
