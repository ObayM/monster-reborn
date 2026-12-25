#include "../decomp.h"

/* constructs a shared-ref style node: sets vtable and links it into the circular list of the source node */
typedef struct RefNode RefNode;
struct RefNode {
    void *vtbl;         /* 0x00 */
    void *obj;          /* 0x04 */
    RefNode *next;      /* 0x08 */
    RefNode *prev;      /* 0x0c */
};
_Static_assert(offsetof(RefNode, obj) == 4 && offsetof(RefNode, next) == 8 && offsetof(RefNode, prev) == 0xc, "RefNode");

GAME_FN(0x544510, CDECLCALL, void, SharedRef_CopyArchive, (RefNode *self, RefNode *src)) {
    if (self == NULL) return;
    self->vtbl = (void *)ADDR(SharedRef_ArchiveVtable);
    if (src->next != NULL) {
        self->next = src;
        self->prev = src->prev;
        src->prev->next = self;
        src->prev = self;
        self->obj = src->obj;
        return;
    }
    self->next = NULL;
    self->prev = NULL;
    self->obj = src->obj;
}
