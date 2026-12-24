#include "../decomp.h"

/* a buffer several owners can share: they are linked in a ring and the last one frees it */
struct shared { uint32_t table, data, owned, size; struct shared *next, *prev; };

/* sends len bytes to the other player as a "2" packet: type, sender, length, data */
GAME_FN(0x443e60, THISCALL, uint8_t, SendPacket_443e60, (uint8_t *self, const uint8_t *src, uint32_t len))
{
    struct { uint32_t size, data; struct shared hold; } packet;
    volatile struct shared *hold = &packet.hold;
    uint32_t size = len + 7;

    hold->table = 0x5daf40;
    hold->next = hold->prev = &packet.hold;
    uint8_t *data = (uint8_t *)(uintptr_t)CALL_CDECL(0x54a1d0, size);
    hold->data = (uint32_t)(uintptr_t)data;
    hold->owned = 1;
    hold->size = size;

    data[0] = 2;
    FIELD(uint32_t, data, 1) = GAME_VAR(uint32_t, 0x5f3238);
    FIELD(uint16_t, data, 5) = (uint16_t)len;
    uint32_t i = 0;
    for (; i < len / 4 * 4; i += 4) FIELD(uint32_t, data, 7 + i) = FIELD(uint32_t, src, i);
    for (; i < len; i++) data[7 + i] = src[i];

    packet.data = (uint32_t)(uintptr_t)data;
    packet.size = size;
    uint32_t link = FIELD(uint32_t, self, 4);
    if (link) CALL_STD(FIELD(uint32_t, FIELD(uint32_t, link, 0), 0x1c), link, FIELD(uint32_t, self, 0x4c), &packet, 1, 0, 0, &len, 8);

    struct shared *next = hold->next;
    hold->table = 0x5daf40;
    if (next == &packet.hold) CALL_CDECL(0x54a2d0, hold->data);
    else if (next) {
        next->prev = hold->prev;
        hold->prev->next = hold->next;
    }
    return 1;
}
