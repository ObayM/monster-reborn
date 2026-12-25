#include "../decomp.h"

/* the links of a node in the packet list */
typedef struct PacketListNode PacketListNode;
struct PacketListNode {
    PacketListNode *next; /* 0x00 */
    PacketListNode *prev; /* 0x04 */
};

/* takes the first node off the list and returns it through the out pointer */
GAME_FN(0x4443f0, THISCALL, uint32_t, List_PopHead, (PacketListNode **head, PacketListNode **out, uint32_t unused)) {
    PacketListNode *node = *head;
    *head = node->next;
    *out = node;
    return (uint32_t)out;
}
