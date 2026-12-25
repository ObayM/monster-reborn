#include "../types/surface.h"

/* the object behind a "new card" badge: screen object base, its SharedRef ring node and its surface */
typedef struct Node Node;
struct Node {
    uint32_t vtbl;          /* 0x00 */
    uint8_t pad04[0x0c];
    SharedRef ref;          /* 0x10 */
    uint8_t pad20[0x28];
    Surface surface;        /* 0x48 */
};
_Static_assert(offsetof(Node, ref) == 0x10 && offsetof(Node, surface) == 0x48, "Node");

GAME_FN(0x464450, THISCALL, uint32_t, NewBadge_Destruct, (Node *self))
{
    SharedRef *ref = &self->ref;

    self->vtbl = ADDR(NewBadge_Vtable);
    CALL(Surface_Destruct, &self->surface);
    ref->vtbl = ADDR(BadgeRef_Vtable);

    if (ref->next != 0) {
        if (ref->next == ref) {
            void *obj = ref->obj;
            if (obj != 0) {
                uint32_t vtbl = *(uint32_t *)obj;
                CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0), obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
