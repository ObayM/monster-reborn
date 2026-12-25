#include "../decomp.h"

/* a list node holding a Packet: the Packet's vtable sits right after the two links */
typedef struct PacketNode PacketNode;
struct PacketNode {
    PacketNode *next; /* 0x00 */
    PacketNode *prev; /* 0x04 */
    void **vtbl;      /* 0x08  vtable of the embedded Packet */
};
_Static_assert(offsetof(PacketNode, next) == 0 && offsetof(PacketNode, prev) == 4 && offsetof(PacketNode, vtbl) == 8, "PacketNode");

/* unlinks a node from its circular list, destroys the embedded Packet, frees the node and counts one packet less */
GAME_FN(0x4443b0, THISCALL, uint32_t, List_ErasePacket, (uint8_t *self, uint32_t *out, PacketNode *node)) {
    PacketNode *next = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    CALL_THIS((uint32_t)(*node->vtbl), &node->vtbl, 0);
    CALL(Mem_Free, node);
    FIELD(uint32_t, self, 8) -= 1;
    *out = (uint32_t)next;
    return (uint32_t)out;
}
