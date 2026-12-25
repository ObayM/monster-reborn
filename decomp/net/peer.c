/* DirectPlay peer, hosting, joining, packets */
#include "../types/net_peer.h"
#include "../pictures.h"
#include "../pixels.h"
#include "../types/session.h"
#include "../types/win_app.h"

GAME_EMPTY_INIT(0x443430, NetPeer_StaticInit)

/* constructor for the NetPeer singleton: an empty session reference, an empty packet list,
 * the lock, the two player name strings, then COM setup */
GAME_FN(0x443460, THISCALL, uint32_t *, NetPeer_Construct, (NetPeer *self)) {
    self->session.obj = NULL;
    self->session.vtbl = ADDR(SessionRef_Vtable);
    self->session.prev = NULL;
    self->session.next = NULL;
    self->packets_alloc = 0;

    uint32_t *sentinel = (uint32_t *)CALL(Mem_Alloc, 0x20);
    sentinel[0] = (uint32_t)sentinel;
    sentinel[1] = (uint32_t)sentinel;
    self->packets_head = (uint32_t)sentinel;
    self->packet_count = 0;

    CALL(Lockable_Construct, self->lock);
    CALL(Array_ConstructEach, self->player_names, 0x10, 2, AT_Vector_ConstructElement, AT_RefString_Tidy);

    self->vtbl = ADDR(NetPeer_Vtable);
    Net_Object = self;
    self->peer = 0;
    self->is_host = 0;

    if (CALL(Com_InitThread) != 0) {
        self->com_ready = 0;
        return (uint32_t *)self;
    }
    self->com_ready = 1;
    return (uint32_t *)self;
}

GAME_DELETE(0x443530, NetPeer_Delete, NetPeer_Destruct)

/* destructor: tears down the 0x14/0x24/0x50 members, clears the list at +0x18, and releases the shared ref at +0x08 */
GAME_FN(0x443550, THISCALL, void, NetPeer_Destruct, (NetPeer *peer)) {
    uint32_t tmp = 0;
    SharedRef *session = &peer->session;
    uint32_t *head;
    uint32_t *node;

    peer->vtbl = ADDR(NetPeer_Vtable);
    CALL(NetPeer_Reset, peer);
    CALL(Com_ReleaseThread);
    CALL(Array_DestructEach, peer->player_names, 0x10, 2, AT_RefString_Tidy);
    CALL(Lockable_Destruct, (Lockable *)peer->lock);

    head = (uint32_t *)peer->packets_head;
    node = (uint32_t *)*head;
    while (node != head) {
        uint32_t *next = (uint32_t *)*node;
        CALL(List_ErasePacket, (uint8_t *)&peer->packets_alloc, &tmp, node);
        node = next;
    }
    CALL(Mem_Free, peer->packets_head);
    peer->packets_head = 0;
    peer->packet_count = 0;

    session->vtbl = ADDR(SessionRef_Vtable);
    SHARED_REF_LEAVE(session, CALL_THIS(*(uint32_t *)*(uint32_t *)obj, obj, 1))
    session->vtbl = ADDR(BaseRef_Vtable);
}

/* initializes the peer: creates the DirectPlay COM object, registers the callback and builds the Session */
GAME_FN(0x443650, THISCALL, uint32_t, NetPeer_Initialize, (NetPeer *self)) {
    CALL(NetPeer_Reset, self);

    WIN32(InterlockedExchange, &self->player_count, 0);
    uint8_t com_ready = self->com_ready;
    self->player_ids[1] = 0;
    self->player_ids[0] = 0;
    if (com_ready == 0) {
        return 0x80004005;
    }

    uint32_t hr = WIN32(CoCreateInstance, ADDR(Net_ClsidDplay8Peer), 0, 1, ADDR(Net_IidDplay8Peer), &self->peer);
    if ((int32_t)hr < 0) {
        return hr;
    }

    uint32_t peer = self->peer;
    uint32_t peer_vtable = *(uint32_t *)peer;
    hr = CALL_STD(((uint32_t *)peer_vtable)[3], peer, 0, AT_NetPeer_Callback, 1);
    if ((int32_t)hr < 0) {
        return hr;
    }

    void *memory = (void *)CALL(Mem_Alloc, 0x2a0);
    Session *session = NULL;
    if (memory != NULL) {
        uint32_t instance = WinApp_Instance;
        uint32_t window = CALL(WinApp_GetCurrentWindow, ADDR(NetPeer_AppGuid));
        session = (Session *)CALL(Session_Construct, memory, instance, window, ADDR(NetPeer_AppGuid));
    }

    SharedRef *session_ref = &self->session;
    uint32_t ref_vtable = session_ref->vtbl;
    CALL_THIS(((uint32_t *)ref_vtable)[1], session_ref);

    if (session != NULL) {
        self->session.obj = session;
        self->session.prev = session_ref;
        self->session.next = session_ref;
    }

    uint32_t peer_now = self->peer;
    Session *current = (Session *)self->session.obj;
    CALL(Session_SetPeer, current, peer_now);

    Session *live = (Session *)self->session.obj;
    live->max_players = 2;
    return 0;
}

/* The function DirectPlay calls, passes on to the peer. */
GAME_FN(0x443760, STDCALL, uint32_t, NetPeer_Callback, (uint32_t context, uint32_t kind, uint32_t message)) {
    NetPeer *peer = Net_Object;
    if (peer == NULL) {
        return 0;
    }
    return CALL(NetPeer_HandleMessage, peer, context, kind, message);
}

/* hosts a session: copies the player name into it, sets the port and starts hosting */
GAME_FN(0x443790, THISCALL, uint32_t, NetPeer_Host, (NetPeer *self, const uint8_t *name, uint32_t port)) {
    if (self->session.obj == NULL)
        return 0x80004005;
    self->is_host = 1;

    Session *session = self->session.obj;
    CALL(Multibyte_CopyN, session->player_name, name, 0x103);
    session->player_name[0x103] = 0;

    session = self->session.obj;
    session->port = port;

    int32_t result = (int32_t)CALL(Session_Host, self->session.obj);
    if (result >= 0)
        CALL_THIS(FIELD(uint32_t, self->session.vtbl, 4), &self->session);
    return (uint32_t)result;
}

/* sets the port to search on and starts the search for hosts */
GAME_FN(0x4437f0, THISCALL, uint32_t, NetPeer_FindHosts, (NetPeer *self, const uint8_t *host, uint32_t port)) {
    Session *session = self->session.obj;
    if (session == NULL)
        return 0;
    session->port = port;
    uint32_t window = CALL(WinApp_GetCurrentWindow, host);
    return CALL(Session_FindHosts, session, window, host);
}

/* stops an ongoing host search on the bound session */
GAME_FN(0x443820, THISCALL, uint32_t, NetPeer_StopSearch, (NetPeer *self)) {
    Session *session = self->session.obj;
    if (session == NULL)
        return 0;
    uint32_t window = CALL(WinApp_GetCurrentWindow);
    return CALL(Session_Close, session, window);
}

/* locks the host list of the bound session, or returns zero if there is none */
GAME_FN(0x443840, THISCALL, uint32_t, NetPeer_LockHostList, (NetPeer *self)) {
    Session *session = self->session.obj;
    if (session == NULL)
        return 0;
    return CALL(Session_LockHosts, session);
}

GAME_FN(0x443850, THISCALL, void, NetPeer_UnlockHostList, (NetPeer *self)) {
    Session *session = self->session.obj;
    if (session != NULL)
        CALL(Session_UnlockHosts, session);
}

/* joins the session under the given player name and host id */
GAME_FN(0x443860, THISCALL, int32_t, NetPeer_Join, (NetPeer *self, const uint8_t *name, uint32_t host_id)) {
    Session *session = self->session.obj;
    if (session == NULL)
        return (int32_t)0x80004005;

    self->is_host = 0;
    session = self->session.obj;
    CALL(Multibyte_CopyN, session->player_name, name, 0x103);
    session->player_name[0x103] = 0;

    uint32_t window = CALL(WinApp_GetCurrentWindow, host_id);
    session = self->session.obj;
    int32_t result = (int32_t)CALL(Session_Join, session, window, host_id);
    if (result >= 0)
        CALL_THIS(FIELD(uint32_t, self->session.vtbl, 4), &self->session);
    return result;
}

/* tears down a manager: releases its sub-object and interface pointer, then drains a locked list of objects, destroying each one */
GAME_FN(0x4438d0, THISCALL, uint32_t, NetPeer_Close, (NetPeer *self)) {
    SharedRef *session = &self->session;
    VCALL(session, 0x04);

    uint32_t *peer = (uint32_t *)self->peer;
    if (peer) {
        CALL_STD(((uint32_t *)peer[0])[0x60 / 4], peer, 0);
        peer = (uint32_t *)self->peer;
        if (peer) {
            CALL_STD(((uint32_t *)peer[0])[2], peer);
            self->peer = 0;
        }
    }

    Lockable *lock = (Lockable *)&self->lock;
    CALL(Lockable_Enter, lock);

    uint32_t *sentinel = (uint32_t *)self->packets_head;
    uint32_t *cur = (uint32_t *)sentinel[0];
    while (cur != sentinel) {
        uint32_t *node = cur;
        cur = (uint32_t *)node[0];
        *(uint32_t *)node[1] = node[0];
        ((uint32_t *)node[0])[1] = node[1];
        Packet *packet = (Packet *)(node + 2);
        VCALL(packet, 0x00, 0);
        CALL(Mem_Free, node);
        self->packet_count--;
    }

    CALL(Lockable_Leave, lock);
    return 0;
}

/* thin forwarding wrapper: passes its object through to NetPeer_Close and reports success */
GAME_FN(0x443960, THISCALL, uint32_t, NetPeer_Reset, (NetPeer *peer)) {
    CALL(NetPeer_Close, peer);
    return 0;
}

/* whole words first, then the bytes left over */
static void Text_Copy(uint32_t dest, uint32_t source, uint32_t length)
{
    for (uint32_t words = length >> 2; words != 0; words--) {
        *(volatile uint32_t *)dest = *(volatile uint32_t *)source;
        dest += 4;
        source += 4;
    }
    for (uint32_t bytes = length & 3; bytes != 0; bytes--)
        *(volatile uint8_t *)dest++ = *(volatile uint8_t *)source++;
}

static uint32_t Text_Of(const volatile String *s)
{
    uint32_t text = *(volatile uint32_t *)&s->text;
    if (text == 0)
        text = ADDR(String_Empty);
    return text;
}

/* copies one of the peer's stored player names into the String at dst */
GAME_FN(0x443970, THISCALL, uint32_t, NetPeer_GetPlayerName, (uint32_t self, uint32_t dst, uint32_t player)) {
    volatile String *src = (volatile String *)(self + offsetof(NetPeer, player_names) + player * sizeof(String));
    volatile String *copy = (volatile String *)dst;
    uint8_t alloc = src->alloc;
    copy->text = NULL;
    copy->alloc = alloc;
    copy->length = 0;
    copy->room = 0;

    uint32_t source_length = src->length;
    uint32_t npos = String_NoPosition;
    uint32_t length = source_length;
    if (npos < length)
        length = npos;

    if (dst == (uint32_t)src) {
        uint32_t erased = npos;
        if (length > 0)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, dst);
        uint32_t remaining = copy->length - length;
        if (remaining < erased)
            erased = remaining;
        if (erased > 0) {
            uint32_t moved = remaining - erased;
            uint32_t at = length + (uint32_t)copy->text;
            CALL(Mem_MoveBytes, at, at + erased, moved);
            uint32_t new_length = copy->length - erased;
            uint32_t reserved = CALL(String_Reserve, dst, new_length, 0);
            if (reserved & 0xff)
                CALL(String_SetLength, dst, new_length);
        }
        CALL(Str_Unshare, dst);
        return dst;
    }

    if (length > 0 && length == source_length) {
        uint32_t text = *(volatile uint32_t *)&src->text;
        if (text == 0)
            text = ADDR(String_Empty);
        if (*(volatile uint8_t *)(text - 1) < 0xfe) {
            CALL(String_Tidy, dst, 1);
            uint32_t shared = Text_Of(src);
            copy->text = (char *)shared;
            copy->length = src->length;
            copy->room = src->room;
            uint8_t users = *(volatile uint8_t *)(shared - 1);
            users++;
            *(volatile uint8_t *)(shared - 1) = users;
            return dst;
        }
    }

    uint32_t reserved = CALL(String_Reserve, dst, length, 1);
    if (reserved & 0xff) {
        uint32_t source = Text_Of(src);
        Text_Copy((uint32_t)copy->text, source, length);
        uint32_t text = *(volatile uint32_t *)&copy->text;
        copy->length = length;
        *(volatile uint8_t *)(text + length) = 0;
    }
    return dst;
}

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

/* sets the object's vtable pointer */
GAME_FN(0x443e10, THISCALL, void, Packet_ConstructBase, (uint32_t *self)) {
    *self = ADDR(PacketBase_Vtable);
}

/* resets an object's vtable and optionally frees it */
GAME_FN(0x443e20, THISCALL, uint32_t *, Packet_DeleteBase, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(PacketBase_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}

/* sends a block of bytes to the other player, returns whether it worked */
GAME_FN(0x443e40, CDECLCALL, uint32_t, Net_SendPacket, (uint32_t data, uint32_t length)) {
    uint32_t result = CALL(NetPeer_SendData, Net_Object, data, length);
    return result & 0xff;
}

/* a buffer several owners can share: they are linked in a ring and the last one frees it */
struct shared { uint32_t table, data, owned, size; struct shared *next, *prev; };

/* sends len bytes to the other player as a "2" packet: type, sender, length, data */
GAME_FN(0x443e60, THISCALL, uint8_t, NetPeer_SendData, (uint8_t *self, const uint8_t *src, uint32_t len))
{
    struct { uint32_t size, data; struct shared hold; } packet;
    volatile struct shared *hold = &packet.hold;
    uint32_t size = len + 7;

    hold->table = ADDR(Packet_Vtable);
    hold->next = hold->prev = &packet.hold;
    uint8_t *data = (uint8_t *)(uintptr_t)CALL(Mem_Alloc, size);
    hold->data = (uint32_t)(uintptr_t)data;
    hold->owned = 1;
    hold->size = size;

    data[0] = 2;
    FIELD(uint32_t, data, 1) = NetPeer_LocalId;
    FIELD(uint16_t, data, 5) = (uint16_t)len;
    uint32_t i = 0;
    for (; i < len / 4 * 4; i += 4) FIELD(uint32_t, data, 7 + i) = FIELD(uint32_t, src, i);
    for (; i < len; i++) data[7 + i] = src[i];

    packet.data = (uint32_t)(uintptr_t)data;
    packet.size = size;
    uint32_t link = FIELD(uint32_t, self, 4);
    if (link) CALL_STD(FIELD(uint32_t, FIELD(uint32_t, link, 0), 0x1c), link, FIELD(uint32_t, self, 0x4c), &packet, 1, 0, 0, &len, 8);

    struct shared *next = hold->next;
    hold->table = ADDR(Packet_Vtable);
    if (next == &packet.hold) CALL(Mem_Free, hold->data);
    else if (next) {
        next->prev = hold->prev;
        hold->prev->next = hold->next;
    }
    return 1;
}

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

/* Copies the next received packet, returns its length or 0. */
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

GAME_FN(0x444210, CDECLCALL, uint32_t, NetPeer_AmHost, (void)) {
    return FIELD(uint8_t, Net_Object, 0x41);
}

/* True once the connection knows both players. */
GAME_FN(0x444220, CDECLCALL, uint32_t, NetPeer_HasBothPlayers, (void)) {
    return FIELD(uint32_t, (uint8_t *)(uint32_t)Net_Object, 0x44) == 2;
}

/* Thunk: closes the connection of the global Net_Object. */
GAME_FN(0x444230, CDECLCALL, uint32_t, NetPeer_Disconnect, (void)) {
    return CALL(NetPeer_Close, Net_Object);
}

GAME_REF_DESTRUCT(0x444240, SharedRef_DestructSession, SessionRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x444370, SharedRef_DeleteSession, SharedRef_DestructSession)
