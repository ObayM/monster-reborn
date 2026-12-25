#include "../types/net_peer.h"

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
