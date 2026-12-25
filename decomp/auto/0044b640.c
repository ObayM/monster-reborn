#include "../decomp.h"

/* Constructs a shared-ref node at self and links it into the circular list of other (if other is sharing) */
typedef struct SharedRefB SharedRefB;
struct SharedRefB {
    void *vtbl;         /* 0x00 */
    uint32_t obj;       /* 0x04 */
    SharedRefB *next;   /* 0x08 */
    SharedRefB *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRefB, obj) == 4 && offsetof(SharedRefB, next) == 8 && offsetof(SharedRefB, prev) == 0xc, "SharedRefB");

GAME_FN(0x44b640, CDECLCALL, void, SharedRef_CopyReplayEvent, (SharedRefB *self, SharedRefB *other)) {
    if (self == NULL) return;
    FIELD(uint32_t, self, 0) = ADDR(SharedRef_ReplayEventVtable);
    if (other->next != NULL) {
        self->next = other;
        self->prev = other->prev;
        other->prev->next = self;
        other->prev = self;
        self->obj = other->obj;
        return;
    }
    self->next = NULL;
    self->prev = NULL;
    self->obj = other->obj;
}
