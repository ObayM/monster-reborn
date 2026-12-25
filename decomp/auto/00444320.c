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
