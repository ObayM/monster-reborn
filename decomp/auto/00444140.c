#include "../types/net_peer.h"

/* Copies the next received packet into dst and returns its length, or 0 if there is none. */
GAME_FN(0x444140, CDECLCALL, uint32_t, Net_ReadPacket, (uint32_t *dst)) {
    Packet local;
    CALL(NetPeer_PopPacket, Net_Object, &local);

    uint32_t count = local.size;
    if (count != 0) {
        uint32_t words = count >> 2;
        for (uint32_t i = 0; i < words; i++)
            dst[i] = ((uint32_t *)local.data)[i];
        uint32_t off = words << 2;
        for (uint32_t i = 0; i < (count & 3); i++)
            ((uint8_t *)dst)[off + i] = local.data[off + i];
    }

    local.vtbl = ADDR(Packet_Vtable);
    Packet *next = local.next;
    if (next != NULL) {
        if (next == &local) {
            CALL(Mem_Free, local.data);
            return count;
        }
        next->prev = local.prev;
        local.prev->next = next;
    }
    return count;
}
