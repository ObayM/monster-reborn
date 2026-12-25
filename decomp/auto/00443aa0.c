#include "../types/net_peer.h"
#include "../pictures.h"
#include "../pixels.h"
#include "../types/session.h"

/* DirectPlay's DPN_PLAYER_INFO */
typedef struct DpnPlayerInfo {
    uint32_t size;
    uint32_t flags;
    uint32_t name;          /* wchar_t * */
    uint32_t data;
    uint32_t data_size;
    uint32_t player_flags;
} DpnPlayerInfo;

/* a player entered the session: read its info block and record its name and id */
static void player_joined(NetPeer *self, uint32_t player)
{
    uint32_t size = 0;
    uint32_t result;
    do {
        uint32_t peer = self->peer;
        result = CALL_STD(VIRTUAL(peer, PEER_GET_PEER_INFO), peer, player, 0, &size, 0);
    } while (result == 0x80158150);
    if (result != 0x80158100) return;

    DpnPlayerInfo *info = (DpnPlayerInfo *)CALL(Mem_Alloc, size);
    __builtin_memset(info, 0, size);
    info->size = 0x18;
    uint32_t peer = self->peer;
    if ((int)CALL_STD(VIRTUAL(peer, PEER_GET_PEER_INFO), peer, player, info, &size, 0) >= 0) {
        char name[0x100];
        CALL(String_WideToAnsiChecked, name, info->name, 0x100);
        int slot = !(info->player_flags & 2);
        String *name_slot = &self->player_names[slot];
        uint32_t length = __builtin_strlen(name);
        if ((uint8_t)CALL(String_Reserve, name_slot, length, 1)) {
            __builtin_memcpy(name_slot->text, name, length);
            name_slot->length = length;
            name_slot->text[length] = 0;
        }
        self->player_ids[slot] = player;
        if (info->player_flags & 2) NetPeer_LocalId = player;
        if (info->player_flags & 4) NetPeer_HostId = player;
    }
    if (info) CALL(Mem_Free, info);
}

/* a data block arrived: copy it into a Packet and queue it on the peer's list */
static void data_came(NetPeer *self, const uint8_t *buffer)
{
    uint32_t size = FIELD(uint16_t, buffer, 5);
    Packet packet = { .vtbl = ADDR(Packet_Vtable), .next = &packet, .prev = &packet };
    packet.data = (uint8_t *)CALL(Mem_Alloc, size);
    packet.owned = 1;
    packet.size = size;
    __builtin_memcpy(packet.data, buffer + 7, size);

    CALL(Lockable_Enter, self->lock);
    uint32_t *head = (uint32_t *)self->packets_head;
    uint32_t last = head[1];
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0x20);
    node[0] = head ? (uint32_t)head : (uint32_t)node;
    node[1] = last ? last : (uint32_t)node;
    head[1] = (uint32_t)node;
    *(uint32_t *)node[1] = (uint32_t)node;
    CALL(Packet_Copy, node + 2, &packet);
    self->packet_count++;
    CALL(Lockable_Leave, self->lock);

    if (packet.next == &packet) {
        CALL(Mem_Free, packet.data);
    } else if (packet.next) {
        packet.next->prev = packet.prev;
        packet.prev->next = packet.next;
    }
}

/* what DirectPlay calls when something happens in a network game */
GAME_FN(0x443aa0, STDCALL, uint32_t, NetPeer_HandleMessage, (NetPeer *self, uint32_t context, uint32_t kind, uint8_t *message)) {
    switch (kind) {
    case 0xffff0007:
        player_joined(self, FIELD(uint32_t, message, 4));
        WIN32(InterlockedIncrement, &self->player_count);
        break;
    case 0xffff0009:
        WIN32(InterlockedDecrement, &self->player_count);
        break;
    case 0xffff000d:
        NetPeer_HostId = FIELD(uint32_t, message, 4);
        break;
    case 0xffff0011:
        if (FIELD(uint32_t, message, 0x10) >= 1 && *FIELD(uint8_t *, message, 0xc) == 2)
            data_came(self, FIELD(uint8_t *, message, 0xc));
        break;
    case 0xffff0016:
        NetPeer_Error = 0x80158160;
        break;
    }
    Session *session = (Session *)self->session.obj;
    return session ? CALL(Session_OnSearchMessage, session, context, kind, message) : 0;
}
