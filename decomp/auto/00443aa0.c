#include "../pictures.h"

/* a shared block of bytes: everyone holding the same block is linked in a ring, the last one frees it */
typedef struct Packet_443aa0 { uint32_t vtable, data, owned, size; struct Packet_443aa0 *next, *prev; } Packet_443aa0;
/* DirectPlay's DPN_PLAYER_INFO */
typedef struct { uint32_t size, flags, name, data, data_size, player_flags; } PlayerInfo_443aa0;

static void player_joined_443aa0(uint8_t *self, uint32_t player)
{
    uint32_t size = 0, result;
    do {
        uint32_t peer = FIELD(uint32_t, self, 4);
        result = CALL_STD(VIRTUAL(peer, 0x54), peer, player, 0, &size, 0);
    } while (result == 0x80158150);
    if (result != 0x80158100) return;

    PlayerInfo_443aa0 *info = (PlayerInfo_443aa0 *)CALL_CDECL(0x54a1d0, size);
    __builtin_memset(info, 0, size);
    info->size = 0x18;
    uint32_t peer = FIELD(uint32_t, self, 4);
    if ((int)CALL_STD(VIRTUAL(peer, 0x54), peer, player, info, &size, 0) >= 0) {
        char name[0x100];
        CALL_CDECL(0x401d40, name, info->name, 0x100);
        int other = !(info->player_flags & 2);
        uint8_t *shown = self + 0x50 + other * 0x10;
        uint32_t length = __builtin_strlen(name);
        if ((uint8_t)CALL_THIS(0x402980, shown, length, 1)) {
            __builtin_memcpy(FIELD(char *, shown, 4), name, length);
            FIELD(uint32_t, shown, 8) = length;
            FIELD(char *, shown, 4)[length] = 0;
        }
        FIELD(uint32_t, self, 0x48 + other * 4) = player;
        if (info->player_flags & 2) GAME_VAR(uint32_t, 0x5f3238) = player;
        if (info->player_flags & 4) GAME_VAR(uint32_t, 0x5f323c) = player;
    }
    if (info) CALL_CDECL(0x54a2d0, info);
}

static void data_came_443aa0(uint8_t *self, const uint8_t *data)
{
    uint32_t size = FIELD(uint16_t, data, 5);
    Packet_443aa0 packet = { .vtable = 0x5daf40, .next = &packet, .prev = &packet };
    packet.data = CALL_CDECL(0x54a1d0, size);
    packet.owned = 1;
    packet.size = size;
    __builtin_memcpy((void *)packet.data, data + 7, size);

    CALL_THIS(0x496670, self + 0x24);
    uint32_t *list = FIELD(uint32_t *, self, 0x1c), last = list[1];
    uint32_t *node = (uint32_t *)CALL_CDECL(0x54a1d0, 0x20);
    node[0] = list ? (uint32_t)list : (uint32_t)node;
    node[1] = last ? last : (uint32_t)node;
    list[1] = (uint32_t)node;
    *(uint32_t *)node[1] = (uint32_t)node;
    CALL_CDECL(0x444400, node + 2, &packet);
    FIELD(uint32_t, self, 0x20)++;
    CALL_THIS(0x496680, self + 0x24);

    if (packet.next == &packet) {
        CALL_CDECL(0x54a2d0, packet.data);
    } else if (packet.next) {
        packet.next->prev = packet.prev;
        packet.prev->next = packet.next;
    }
}

/* what DirectPlay calls when something happens in a network game */
GAME_FN(0x443aa0, STDCALL, uint32_t, NetworkMessage_443aa0, (uint8_t *self, uint32_t context, uint32_t kind, uint8_t *message)) {
    switch (kind) {
    case 0xffff0007:
        player_joined_443aa0(self, FIELD(uint32_t, message, 4));
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d4), self + 0x44);
        break;
    case 0xffff0009:
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), self + 0x44);
        break;
    case 0xffff000d:
        GAME_VAR(uint32_t, 0x5f323c) = FIELD(uint32_t, message, 4);
        break;
    case 0xffff0011:
        if (FIELD(uint32_t, message, 0x10) >= 1 && *FIELD(uint8_t *, message, 0xc) == 2)
            data_came_443aa0(self, FIELD(uint8_t *, message, 0xc));
        break;
    case 0xffff0016:
        GAME_VAR(uint32_t, 0x5f3230) = 0x80158160;
        break;
    }
    uint32_t next = FIELD(uint32_t, self, 0xc);
    return next ? CALL_STD(0x401c00, next, context, kind, message) : 0;
}
