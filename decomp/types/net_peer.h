/* The DirectPlay connection to the other player */
#pragma once
#include "std.h"

/* a received or outgoing block of bytes, everyone holding it is on one ring (vtable Packet_Vtable) */
typedef struct Packet {
    uint32_t vtbl;              /* 0x00 */
    uint8_t *data;              /* 0x04 */
    uint32_t owned;             /* 0x08 */
    uint32_t size;              /* 0x0c */
    struct Packet *next;        /* 0x10 */
    struct Packet *prev;        /* 0x14 */
} Packet;
_Static_assert(sizeof(Packet) == 0x18, "Packet");

typedef struct NetPeer {        /* vtable NetPeer_Vtable, the one in NetPeer_Instance */
    uint32_t vtbl;              /* 0x00 */
    uint32_t peer;              /* 0x04  IDirectPlay8Peer */
    SharedRef session;          /* 0x08  to the Session of session.h */
    uint8_t packets_alloc;      /* 0x18  std::list of Packet */
    uint32_t packets_head;      /* 0x1c */
    uint32_t packet_count;      /* 0x20 */
    uint8_t lock[0x1c];         /* 0x24  a vtable and a CRITICAL_SECTION */
    uint8_t com_ready;          /* 0x40 */
    uint8_t is_host;            /* 0x41 */
    int32_t player_count;       /* 0x44 */
    uint32_t player_ids[2];     /* 0x48  this player, then the other */
    String player_names[2];     /* 0x50 */
} NetPeer;
_Static_assert(sizeof(NetPeer) == 0x70, "NetPeer");
_Static_assert(offsetof(NetPeer, is_host) == 0x41, "NetPeer.is_host");
_Static_assert(offsetof(NetPeer, player_names) == 0x50, "NetPeer.player_names");
