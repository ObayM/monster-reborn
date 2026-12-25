/* The DirectPlay session: the hosts found on the network and the game hosted or joined (vtable Session_Vtable) */
#pragma once
#include "std.h"

/* one host that answered the search */
typedef struct SessionHost SessionHost;
struct SessionHost {
    uint32_t desc;              /* 0x00  copy of its DPN_APPLICATION_DESC, 0x48 bytes */
    uint32_t host_address;      /* 0x04  IDirectPlay8Address */
    uint32_t device_address;    /* 0x08  IDirectPlay8Address */
    uint32_t heard_at;          /* 0x0c  timeGetTime() of its last answer */
    uint32_t active;            /* 0x10  0: gone quiet, the node can be used again */
    uint32_t id;                /* 0x14 */
    SessionHost *next;          /* 0x18 */
};
_Static_assert(sizeof(SessionHost) == 0x1c, "SessionHost");

typedef struct Session {
    uint32_t vtbl;              /* 0x00 */
    uint32_t peer;              /* 0x04  IDirectPlay8Peer */
    uint8_t lock[0x18];         /* 0x08  CRITICAL_SECTION around the host list */
    uint32_t app_guid[4];       /* 0x20 */
    uint32_t unknown_30;        /* 0x30 */
    uint32_t unknown_34;        /* 0x34 */
    uint32_t unknown_38;        /* 0x38 */
    uint32_t unknown_3c;        /* 0x3c */
    uint32_t max_players;       /* 0x40 */
    uint32_t port;              /* 0x44  0: DirectPlay's own choice */
    char player_name[0x104];    /* 0x48 */
    char host_name[0x104];      /* 0x14c  the address typed in to join */
    uint32_t searching;         /* 0x250 */
    SessionHost hosts;          /* 0x254  end of the list, its next is the first host */
    uint32_t hosts_changed;     /* 0x270 */
    uint32_t search_handle;     /* 0x274 */
    uint32_t hosting;           /* 0x278 */
    uint32_t host_timeout;      /* 0x27c  milliseconds */
    uint32_t joining;           /* 0x280 */
    uint32_t join_handle;       /* 0x284 */
    uint32_t unknown_288;       /* 0x288 */
    uint32_t join_result;       /* 0x28c  HRESULT */
    uint32_t provider[4];       /* 0x290  GUID of the DirectPlay service provider */
} Session;
_Static_assert(sizeof(Session) == 0x2a0, "Session");
_Static_assert(offsetof(Session, hosts) == 0x254, "Session.hosts");
_Static_assert(offsetof(Session, provider) == 0x290, "Session.provider");

/* slots of IDirectPlay8Peer and IDirectPlay8Address that are called by offset */
enum {
    PEER_CONNECT = 0x18,
    PEER_HOST = 0x24,
    PEER_SET_PEER_INFO = 0x50,
    PEER_GET_PEER_INFO = 0x54,
    PEER_ENUM_HOSTS = 0x64,
    PEER_GET_SP_CAPS = 0x84,
    ADDRESS_SET_SP = 0x34,
    ADDRESS_ADD_COMPONENT = 0x48,
};
