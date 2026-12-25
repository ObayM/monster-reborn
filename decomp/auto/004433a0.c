#include "../decomp.h"

typedef struct Node Node;
struct Node {
    uint32_t vtable; /* 0x00 */
    Node *field4;    /* 0x04 */
    Node *field8;    /* 0x08 */
    Node *fieldc;    /* 0x0c */
};
_Static_assert(offsetof(Node, vtable) == 0x00 && offsetof(Node, field4) == 0x04 &&
               offsetof(Node, field8) == 0x08 && offsetof(Node, fieldc) == 0x0c, "Node");

/* initializes a node and links it into a container list, or clears its links if the list is empty */
GAME_FN(0x4433a0, CDECLCALL, Node*, SharedRef_CopyButton, (Node *self, Node *head)) {
    Node *p;

    if (self != NULL) {
        self->vtable = ADDR(ButtonRef_Vtable);
        if (head->field8 != NULL) {
            self->field8 = head;
            self->fieldc = head->fieldc;
            p = head->fieldc;
            p->field8 = self;
            head->fieldc = self;
            self->field4 = head->field4;
        } else {
            self->field8 = NULL;
            self->fieldc = NULL;
            self->field4 = head->field4;
        }
    }
    return self;
}
