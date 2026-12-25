#include "../types/net_peer.h"
#include "../pixels.h"

/* one node of the game's std::list of packets: the links, then the packet itself */
typedef struct PacketListNode PacketListNode;
struct PacketListNode {
    PacketListNode *next;   /* 0x00 */
    PacketListNode *prev;   /* 0x04 */
    Packet packet;          /* 0x08 */
};
_Static_assert(offsetof(PacketListNode, prev) == 4 && offsetof(PacketListNode, packet) == 8, "PacketListNode");

/* the scratch one pop works through: the list head, the out slot, and the local copy of the packet */
typedef struct ListPop {
    uint32_t head;      /* 0x00  the node to take off, List_PopHead updates it */
    uint32_t out;       /* 0x04  where List_PopHead stores the node it took */
    Packet packet;      /* 0x08 */
} ListPop;
_Static_assert(offsetof(ListPop, out) == 4 && offsetof(ListPop, packet) == 8, "ListPop");

/* pops one packet off the received list under a critical section and copies it to out */
GAME_FN(0x443f80, THISCALL, Packet *, NetPeer_PopPacket, (NetPeer *self, Packet *out)) {
    ListPop pop;

    pop.head = 0;
    pop.out = ORIG_STACK(uint32_t, 0x10);
    pop.packet.vtbl = ADDR(Packet_Vtable);
    pop.packet.data = NULL;
    pop.packet.owned = 0;
    pop.packet.size = 0;
    pop.packet.next = NULL;
    pop.packet.prev = NULL;

    if (self->packet_count != 0) {
        PacketListNode *node;
        Packet *source;
        PacketListNode *removed;
        PacketListNode *left;
        PacketListNode *right;
        uint32_t popped;
        uint32_t *vt;

        CALL(Lockable_Enter, self->lock);

        node = *(PacketListNode **)(uintptr_t)self->packets_head;
        source = &node->packet;

        if (&pop.packet != source) {
            /* packet = *source: every copy of a packet sits on one ring */
            if (pop.packet.next != NULL) {
                Packet *next = pop.packet.next;
                Packet *prev = pop.packet.prev;
                if (next == &pop.packet) {
                    CALL(Mem_Free, pop.packet.data);
                } else {
                    next->prev = prev;
                    prev = pop.packet.prev;
                    next = pop.packet.next;
                    prev->next = next;
                }
                pop.packet.prev = NULL;
                pop.packet.next = NULL;
            }

            pop.packet.data = NULL;
            pop.packet.size = 0;

            if (source->next != NULL) {
                pop.packet.next = source;
                pop.packet.prev = source->prev;
                source->prev->next = &pop.packet;
                source->prev = &pop.packet;
            }

            pop.packet.data = source->data;
            pop.packet.owned = source->owned;
            pop.packet.size = source->size;
        }

        pop.head = (uint32_t)node;
        popped = CALL(List_PopHead, &pop.head, &pop.out, 0);
        removed = *(PacketListNode **)(uintptr_t)popped;

        left = removed->prev;
        right = removed->next;
        left->next = right;
        right = removed->next;
        left = removed->prev;
        right->prev = left;

        vt = (uint32_t *)(uintptr_t)removed->packet.vtbl;
        CALL_THIS(vt[0], &removed->packet, 0);
        CALL(Mem_Free, removed);

        self->packet_count--;
        CALL(Lockable_Leave, self->lock);
    }

    {
        uint32_t ring_next = (uint32_t)pop.packet.next;
        uint32_t ring_prev = (uint32_t)pop.packet.prev;
        uint32_t cleanup;
        uint8_t *data;
        uint32_t owned;
        uint32_t size;

        out->vtbl = ADDR(Packet_Vtable);

        if (ring_next != 0) {
            Packet *old_prev = (Packet *)ring_prev;
            out->prev = old_prev;
            out->next = &pop.packet;
            old_prev->next = out;
            cleanup = (uint32_t)pop.packet.next;
            pop.packet.prev = out;
        } else {
            out->prev = NULL;
            out->next = NULL;
            cleanup = ring_next;
        }

        owned = pop.packet.owned;
        data = pop.packet.data;
        out->owned = owned;
        size = pop.packet.size;
        out->data = data;
        out->size = size;
        pop.packet.vtbl = ADDR(Packet_Vtable);

        if (cleanup != 0) {
            if (cleanup == (uint32_t)&pop.packet) {
                CALL(Mem_Free, data);
            } else {
                Packet *next = (Packet *)cleanup;
                Packet *pop_prev;
                Packet *pop_next;
                next->prev = out;
                pop_prev = pop.packet.prev;
                pop_next = pop.packet.next;
                pop_prev->next = pop_next;
            }
        }
    }

    return out;
}
