#include "../decomp.h"

/* shared-pointer style ref release: last owner on the circular list frees the object via 0x54a2d0 */
typedef struct SharedRef2 SharedRef2;
struct SharedRef2 {
    void *vtbl;         /* 0x00 */
    void *obj;          /* 0x04 */
    SharedRef2 *next;   /* 0x08 */
    SharedRef2 *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRef2, obj) == 4 && offsetof(SharedRef2, next) == 8 && offsetof(SharedRef2, prev) == 0xc, "SharedRef2");

GAME_FN(0x54db00, THISCALL, void, SharedRef_Release_54db00, (SharedRef2 *self)) {
    if (self->next) {
        if (self->next == self) {
            CALL_CDECL(0x54a2d0, self->obj);
            self->prev = NULL; self->next = NULL; self->obj = NULL;
            return;
        }
        self->next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL; self->next = NULL;
    }
    self->obj = NULL;
}
