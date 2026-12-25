#include "../decomp.h"

/* initializes a node and conditionally links it into the structure passed as the second argument */
typedef struct Node444400 Node444400;
struct Node444400 {
    uint32_t vtbl;      /* 0x00 */
    uint32_t field04;   /* 0x04 */
    uint32_t field08;   /* 0x08 */
    uint32_t field0c;   /* 0x0c */
    Node444400 *field10; /* 0x10 */
    Node444400 *field14; /* 0x14 */
};
_Static_assert(offsetof(Node444400, vtbl) == 0x00 &&
               offsetof(Node444400, field04) == 0x04 &&
               offsetof(Node444400, field08) == 0x08 &&
               offsetof(Node444400, field0c) == 0x0c &&
               offsetof(Node444400, field10) == 0x10 &&
               offsetof(Node444400, field14) == 0x14, "Node444400");

GAME_FN(0x444400, CDECLCALL, Node444400 *, Packet_Copy, (Node444400 *self, Node444400 *parent)) {
    if (self != NULL) {
        self->vtbl = ADDR(Packet_Vtable);
        if (parent->field10 != NULL) {
            self->field10 = parent;
            self->field14 = parent->field14;
            parent->field14->field10 = self;
            {
                uint32_t v = parent->field04;
                parent->field14 = self;
                self->field04 = v;
            }
            self->field08 = parent->field08;
            self->field0c = parent->field0c;
        } else {
            self->field14 = NULL;
            self->field10 = NULL;
            self->field04 = parent->field04;
            self->field08 = parent->field08;
            self->field0c = parent->field0c;
        }
    }
    return self;
}
