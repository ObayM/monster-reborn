#include "../decomp.h"

/* Splices a range of circular-list nodes backwards from one list into another, invoking a virtual cleanup on overlapping slots */
typedef struct Node Node;
struct Node {
    uint32_t *vtbl;   /* 0x00 */
    uint32_t field4;  /* 0x04 */
    Node *field8;     /* 0x08 */
    Node *fieldc;     /* 0x0c */
};
_Static_assert(offsetof(Node, vtbl) == 0 && offsetof(Node, field4) == 4 &&
               offsetof(Node, field8) == 8 && offsetof(Node, fieldc) == 0xc, "Node");

GAME_FN(0x4794a0, CDECLCALL, Node *, Vector_AssignRefsBackward, (Node *a1, Node *a2, Node *a3)) {
    Node *edi;
    Node *esi;

    if (a1 == a2) {
        return a3;
    }

    edi = a2;
    esi = a3;

    do {
        edi = (Node *)((char *)edi - 0x10);
        esi = (Node *)((char *)esi - 0x10);

        if (esi != edi) {
            CALL_THIS(esi->vtbl[1], esi);

            if (edi->field8 != NULL) {
                esi->field8 = edi;
                esi->fieldc = edi->fieldc;
                edi->fieldc->field8 = esi;
                edi->fieldc = esi;
            }
            esi->field4 = edi->field4;
        }
    } while (edi != a1);

    return esi;
}
