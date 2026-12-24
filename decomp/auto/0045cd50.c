#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;     /* 0x00 */
    void *obj;         /* 0x04 */
    SharedRef *next;   /* 0x08 */
    SharedRef *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x45cd50, THISCALL, void, SharedRef_Release_45cd50, (SharedRef *self)) {
    SharedRef *puVar1 = self->next;
    self->vtbl = 0x5db618;
    if (puVar1 != NULL) {
        if (puVar1 == self) {
            CALL_CDECL(0x54a2d0, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = 0x5da448;
            return;
        }
        puVar1->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = 0x5da448;
}
