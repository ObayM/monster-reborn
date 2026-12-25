#include "../decomp.h"

typedef struct Node_4795f0 Node_4795f0;
struct Node_4795f0 {
    uint32_t vtbl;   /* 0x00 */
    uint32_t field4; /* 0x04 */
    uint32_t field8; /* 0x08 */
    uint32_t fieldc; /* 0x0c */
};
_Static_assert(
    offsetof(Node_4795f0, vtbl) == 0x00 &&
    offsetof(Node_4795f0, field4) == 0x04 &&
    offsetof(Node_4795f0, field8) == 0x08 &&
    offsetof(Node_4795f0, fieldc) == 0x0c,
    "Node_4795f0"
);

/* initializes a node's vtable and links it into the list header when non-empty */
GAME_FN(0x4795f0, CDECLCALL, uint32_t, SharedRef_CopyString, (Node_4795f0 *node, Node_4795f0 *list)) {
    if (node != NULL) {
        node->vtbl = ADDR(SharedRef_StringVtable);
        if (list->field8 != 0) {
            node->field8 = (uint32_t)list;
            node->fieldc = list->fieldc;
            Node_4795f0 *old_tail = (Node_4795f0 *)list->fieldc;
            old_tail->field8 = (uint32_t)node;
            list->fieldc = (uint32_t)node;
            node->field4 = list->field4;
        } else {
            node->field8 = 0;
            node->fieldc = 0;
            node->field4 = list->field4;
        }
        return (uint32_t)node;
    }
    return 0;
}
