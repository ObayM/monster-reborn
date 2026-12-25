#include "../decomp.h"

/* copies the shared buffer held by the global manager into dst and returns its byte length */
typedef struct SharedBuf SharedBuf;
struct SharedBuf {
    uint32_t vtbl;   /* 0x00 */
    uint8_t *data;   /* 0x04 */
    uint32_t unk08;  /* 0x08 */
    uint32_t len;    /* 0x0c */
    SharedBuf *next; /* 0x10 */
    SharedBuf *prev; /* 0x14 */
};
_Static_assert(sizeof(SharedBuf) == 0x18, "SharedBuf size");
_Static_assert(offsetof(SharedBuf, data) == 0x04 && offsetof(SharedBuf, unk08) == 0x08 &&
               offsetof(SharedBuf, len) == 0x0c && offsetof(SharedBuf, next) == 0x10 &&
               offsetof(SharedBuf, prev) == 0x14, "SharedBuf offsets");

/* Copies the next received packet, returns its length or 0. */
GAME_FN(0x444140, CDECLCALL, uint32_t, Net_ReadPacket, (uint32_t *dst)) {
    SharedBuf local;
    uint32_t count;
    uint32_t i, n;

    CALL(NetPeer_PopPacket, (uint32_t)Net_Object, &local);

    count = local.len;
    if (count == 0) {
        SharedBuf *next = local.next;
        local.vtbl = ADDR(Packet_Vtable);
        if (next != NULL) {
            if (next == &local) {
                CALL(Mem_Free, local.data);
                return 0;
            }
            next->prev = local.prev;
            local.prev->next = next;
        }
        return 0;
    }

    n = count >> 2;
    for (i = 0; i < n; i++) {
        dst[i] = ((uint32_t *)local.data)[i];
    }
    {
        uint32_t off = n << 2;
        uint32_t rem = count & 3;
        for (i = 0; i < rem; i++) {
            ((uint8_t *)dst)[off + i] = local.data[off + i];
        }
    }

    {
        uint32_t ret = count;
        SharedBuf *next = local.next;
        local.vtbl = ADDR(Packet_Vtable);
        if (next != NULL) {
            if (next == &local) {
                CALL(Mem_Free, local.data);
                return ret;
            }
            next->prev = local.prev;
            local.prev->next = next;
        }
        return ret;
    }
}
