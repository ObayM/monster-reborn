#include "../decomp.h"

/* shared-reference node constructor: sets vtable and object, links to itself if flag is set */
typedef struct SharedRefNode SharedRefNode;
struct SharedRefNode {
    uint32_t vtbl;          /* 0x00 */
    uint32_t obj;           /* 0x04 */
    SharedRefNode *next;    /* 0x08 */
    SharedRefNode *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRefNode, obj) == 4 && offsetof(SharedRefNode, next) == 8 && offsetof(SharedRefNode, prev) == 0xc, "SharedRefNode");

GAME_FN(0x448e00, THISCALL, SharedRefNode *, SharedRef_ConstructPanel, (SharedRefNode *self, uint32_t obj, uint32_t flag)) {
    self->obj = obj;
    self->vtbl = ADDR(PanelRef_Vtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
        return self;
    }
    self->prev = NULL;
    self->next = NULL;
    return self;
}
