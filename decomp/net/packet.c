/* Shared packet bytes */
#include "../types/net_peer.h"

/* lets go of a packet's place in the ring and resets it to the base vtable */
GAME_FN(0x444320, THISCALL, void, Packet_Destruct, (Packet *self)) {
    Packet *next = self->next;
    self->vtbl = ADDR(Packet_Vtable);
    if (next != NULL) {
        if (next == self) {
            CALL(Mem_Free, self->data);
        } else {
            Packet *prev = self->prev;
            next->prev = prev;
            prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->data = 0;
    self->size = 0;
    self->vtbl = ADDR(PacketBase_Vtable);
}

GAME_DELETE(0x444390, Packet_Delete, Packet_Destruct)

/* makes a copy that joins the parent's ring of packets, or stands alone when the parent is in no ring */
GAME_FN(0x444400, CDECLCALL, Packet *, Packet_Copy, (Packet *copy, Packet *parent)) {
    if (copy != NULL) {
        copy->vtbl = ADDR(Packet_Vtable);
        if (parent->next != NULL) {
            copy->next = parent;
            copy->prev = parent->prev;
            parent->prev->next = copy;
            {
                uint8_t *data = parent->data;
                parent->prev = copy;
                copy->data = data;
            }
            copy->owned = parent->owned;
            copy->size = parent->size;
        } else {
            copy->prev = NULL;
            copy->next = NULL;
            copy->data = parent->data;
            copy->owned = parent->owned;
            copy->size = parent->size;
        }
    }
    return copy;
}
