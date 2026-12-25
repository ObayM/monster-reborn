/* DirectPlay session: host search, hosting, joining */
#include "../pixels.h"
#include "../types/session.h"

/* The DirectPlay session, searching for, hosting and joining games. */
static void Clear_Host(SessionHost *host) {
    host->desc = 0;
    host->host_address = 0;
    host->device_address = 0;
    host->heard_at = 0;
    host->active = 0;
    host->id = 0;
    host->next = NULL;
}

/* The DirectPlay session, searching for, hosting and joining games. */
GAME_FN(0x401000, THISCALL, uint32_t, Session_Construct,
        (Session *self, uint32_t unknown_38, uint32_t unknown_3c, uint32_t *guid)) {
    Clear_Host(&self->hosts);
    Session_NextHostId = Session_NextHostId + 1;
    self->hosts.id = Session_NextHostId;
    self->vtbl = ADDR(Session_Vtable);
    Session_Instance = self;
    self->unknown_38 = unknown_38;
    self->unknown_3c = unknown_3c;
    self->peer = 0;

    self->app_guid[0] = guid[0];
    self->app_guid[1] = guid[1];
    self->app_guid[2] = guid[2];
    self->unknown_34 = 0;
    self->app_guid[3] = guid[3];

    self->joining = 0;
    self->join_handle = 0;
    self->search_handle = 0;
    self->port = 0;
    self->host_timeout = 0;
    self->provider[0] = 0;
    self->provider[1] = 0;
    self->provider[2] = 0;
    self->provider[3] = 0;

    self->max_players = 0;
    CALL(Multibyte_CopyN, self->host_name, ADDR(String_Blank), 0x103);
    WIN32(InitializeCriticalSection, self->lock);

    Clear_Host(&self->hosts);
    self->hosts.next = &self->hosts;
    return (uint32_t)(uintptr_t)self;
}

GAME_DELETE(0x4010d0, Session_Delete, Session_Destruct)

/* destructs an object, freeing its critical section and owned sub-objects */
GAME_FN(0x4010f0, THISCALL, void, Session_Destruct, (Session *self)) {
    self->vtbl = ADDR(Session_Vtable);
    CALL(Session_ClearHosts, self);
    WIN32(DeleteCriticalSection, self->lock);

    uint32_t desc = self->hosts.desc;
    if (desc != 0) {
        uint32_t inner = FIELD(uint32_t, desc, 0x30);
        if (inner != 0) {
            CALL(Mem_Free, inner);
            desc = self->hosts.desc;
            FIELD(uint32_t, desc, 0x30) = 0;
        }
        desc = self->hosts.desc;
        if (desc != 0) {
            CALL(Mem_Free, desc);
            self->hosts.desc = 0;
        }
    }

    uint32_t address = self->hosts.host_address;
    if (address != 0) {
        uint32_t vtbl = *(uint32_t *)address;
        CALL_STD(*(uint32_t *)(vtbl + 8), address);
        self->hosts.host_address = 0;
    }

    address = self->hosts.device_address;
    if (address != 0) {
        uint32_t vtbl = *(uint32_t *)address;
        CALL_STD(*(uint32_t *)(vtbl + 8), address);
        self->hosts.device_address = 0;
    }
}

/* Frees one found host's description and addresses. */
GAME_FN(0x4011b0, THISCALL, void, Session_ReleaseHost, (SessionHost *host)) {
    uint32_t desc = host->desc;
    if (desc != 0) {
        uint32_t inner = FIELD(uint32_t, desc, 0x30);
        if (inner != 0) {
            CALL(Mem_Free, inner);
            desc = host->desc;
            FIELD(uint32_t, desc, 0x30) = 0;
        }
        desc = host->desc;
        if (desc != 0) {
            CALL(Mem_Free, desc);
            host->desc = 0;
        }
    }

    uint32_t address = host->host_address;
    if (address != 0) {
        uint32_t vtbl = *(uint32_t *)address;
        CALL_STD(*(uint32_t *)(vtbl + 8), address);
        host->host_address = 0;
    }

    address = host->device_address;
    if (address != 0) {
        uint32_t vtbl = *(uint32_t *)address;
        CALL_STD(*(uint32_t *)(vtbl + 8), address);
        host->device_address = 0;
    }
}

/* stores a pointer into a field, returning E_INVALIDARG if it is null */
GAME_FN(0x401220, THISCALL, uint32_t, Session_SetPeer, (Session *self, uint32_t peer)) {
    if (peer == 0) {
        return 0x80070057u; /* E_INVALIDARG */
    }
    self->peer = peer;
    return 0;
}

/* runs a check; if it succeeds (non-negative result), runs a follow-up step on the same object */
GAME_FN(0x401240, THISCALL, uint32_t, Session_Host, (Session *self)) {
    uint32_t result = CALL(Session_GetProviderCaps, self);
    if ((int32_t)result >= 0) {
        result = CALL(Session_HostGame, self);
    }
    return result;
}

/* Also sets how long a silent host stays listed. */
GAME_FN(0x401260, THISCALL, int32_t, Session_GetProviderCaps, (Session *self)) {
    uint32_t caps[9];
    int32_t result;
    int i;

    for (i = 0; i < 4; i++)
        self->provider[i] = GAME_VAR(uint32_t, ADDR(Net_Dp8SpTcpipGuid) + 4 * i);

    for (i = 0; i < 9; i++)
        caps[i] = 0;
    caps[0] = 0x24;

    uint32_t peer = self->peer;
    uint32_t vtable = *(uint32_t *)peer;
    uint32_t get_caps_fn = *(uint32_t *)(vtable + PEER_GET_SP_CAPS);
    result = (int32_t)CALL_THIS(get_caps_fn, vtable, peer, self->provider, caps, 0);

    if (result >= 0) {
        self->unknown_30 = 0x01000001;
        self->host_timeout = caps[4] * 3;
        result = 0;
    }
    return result;
}

GAME_FN(0x4012e0, THISCALL, uint32_t, Session_FindHosts, (Session *self, uint32_t arg1, const uint8_t *host)) {
    uint32_t result;

    self->searching = 1;
    CALL(Multibyte_CopyN, self->host_name, host, 0x103);

    result = CALL(Session_GetProviderCaps, self);
    if ((int32_t)result < 0)
        return result;

    result = CALL(Session_EnumHosts, self, arg1);
    if ((int32_t)result < 0)
        return result;
    return 0;
}

/* forwards the incoming ECX value and stack argument to Session_CancelSearch and returns 0 */
GAME_FN(0x401330, THISCALL, uint32_t, Session_Close, (uint32_t self, uint32_t object)) {
    CALL(Session_CancelSearch, self, object);
    return 0;
}

/* Drops old hosts, then locks the host list and returns its sentinel. */
GAME_FN(0x401340, THISCALL, uint32_t, Session_LockHosts, (Session *self)) {
    CALL(Session_DropOldHosts, self);
    WIN32(EnterCriticalSection, &self->lock);
    return (uint32_t)(uintptr_t)&self->hosts;
}

GAME_FN(0x401360, THISCALL, uint32_t, Session_UnlockHosts, (Session *self)) {
    return WIN32(LeaveCriticalSection, &self->lock);
}

/* switches off entries that are older than the time limit */
GAME_FN(0x401370, THISCALL, uint32_t, Session_DropOldHosts, (Session *self)) {
    WIN32(EnterCriticalSection, &self->lock);
    uint32_t now = WIN32(timeGetTime);

    for (SessionHost *host = self->hosts.next; host != &self->hosts; host = host->next) {
        if (host->active && host->heard_at < now - self->host_timeout) {
            host->active = 0;
            self->hosts_changed = 1;
        }
    }

    WIN32(LeaveCriticalSection, &self->lock);
    return 0;
}

/* DPN_PLAYER_INFO, built on the stack to give the local player its name */
typedef struct LocalDesc {
    uint32_t size;    /* 0x00 */
    uint32_t flags;   /* 0x04 */
    void *name;       /* 0x08 */
    uint32_t pad[3];  /* 0x0c */
} LocalDesc;
_Static_assert(offsetof(LocalDesc, name) == 0x08, "LocalDesc");

/* joins the session of the found host with the given id, keeping the async handle */
GAME_FN(0x4013d0, THISCALL, int32_t, Session_Join, (Session *self, uint32_t unused, uint32_t host_id)) {
    uint16_t wide_name[0x104];
    LocalDesc desc;
    SessionHost *host;
    uint32_t peer;
    int32_t hr;

    self->hosting = 0;
    WIN32(EnterCriticalSection, &self->lock);

    for (host = self->hosts.next; host != &self->hosts; host = host->next) {
        if (host->active && host->id == host_id)
            break;
    }

    if (host == &self->hosts) {
        hr = (int32_t)0x80004005;
    } else {
        self->joining = 1;
        CALL(String_AnsiToWideChecked, wide_name, self->player_name, 0x104);
        desc.size = 0x18;
        desc.flags = 1;
        desc.name = wide_name;
        desc.pad[0] = desc.pad[1] = desc.pad[2] = 0;
        peer = self->peer;
        hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)peer + PEER_SET_PEER_INFO), peer,
                               &desc, 0, 0, 0x80000000);
        if (hr >= 0) {
            hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)peer + PEER_CONNECT), peer,
                                   host->desc, host->host_address, host->device_address,
                                   0, 0, 0, 0, 0, 0,
                                   &self->join_handle, 1);
            if (hr >= 0 || hr == (int32_t)0x8000000a)
                hr = 0;
        }
    }

    WIN32(LeaveCriticalSection, &self->lock);
    return hr;
}

/* DPN_APPLICATION_DESC */
typedef struct AppDesc {
    uint32_t size;              /* 0x00 */
    uint32_t flags;             /* 0x04 */
    uint32_t instance[4];       /* 0x08 */
    uint32_t application[4];    /* 0x18 */
    uint32_t rest[8];           /* 0x28 */
} AppDesc;

static int Guid_IsEqual(const uint32_t *a, uint32_t b_addr) {
    const uint32_t *b = (const uint32_t *)b_addr;
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3];
}

/* Creates two DirectPlay address objects for the chosen provider and asks the peer to search the network for hosts. */
GAME_FN(0x4014e0, THISCALL, int32_t, Session_EnumHosts, (Session *self, uint32_t arg))
{
    uint32_t address_device = 0;
    uint32_t address_host = 0;
    int32_t hr;
    uint32_t *provider = self->provider;

    self->hosts_changed = 1;

    hr = (int32_t)WIN32(CoCreateInstance, ADDR(Net_ClsidDplay8Address), 0, 7, ADDR(Net_IidDplay8Address),
                        &address_device);
    if (hr < 0)
        goto cleanup;

    hr = (int32_t)COM_CALL(address_device, ADDRESS_SET_SP, provider);
    if (hr < 0)
        goto cleanup;

    hr = (int32_t)WIN32(CoCreateInstance, ADDR(Net_ClsidDplay8Address), 0, 7, ADDR(Net_IidDplay8Address),
                        &address_host);
    if (hr < 0)
        goto cleanup;

    hr = (int32_t)COM_CALL(address_host, ADDRESS_SET_SP, provider);
    if (hr < 0)
        goto cleanup;

    /* IPX, modem and serial searches take no host name or port */
    if (!Guid_IsEqual(provider, ADDR(Net_Dp8SpIpxGuid)) && !Guid_IsEqual(provider, ADDR(Net_Dp8SpModemGuid))
        && !Guid_IsEqual(provider, ADDR(Net_Dp8SpSerialGuid))) {
        if (CALL(Multibyte_CompareLocale, self->host_name, ADDR(String_Blank)) != 0) {
            uint16_t name_wide[0x104];
            CALL(String_AnsiToWideChecked, name_wide, self->host_name, 0x104);
            uint32_t name_length = CALL(WideStr_Len, name_wide);
            hr = (int32_t)COM_CALL(address_host, ADDRESS_ADD_COMPONENT, ADDR(Session_HostNameBuffer), name_wide,
                                   name_length * 2 + 2, 1);
            if (hr < 0)
                goto cleanup;
        }
        if (self->port != 0) {
            hr = (int32_t)COM_CALL(address_host, ADDRESS_ADD_COMPONENT, ADDR(Session_HostAddress), &self->port, 4, 2);
            if (hr < 0)
                goto cleanup;
        }
    }

    {
        AppDesc desc = {0};
        desc.size = sizeof(AppDesc);
        desc.application[0] = self->app_guid[0];
        desc.application[1] = self->app_guid[1];
        desc.application[2] = self->app_guid[2];
        desc.application[3] = self->app_guid[3];

        uint32_t without_host = 0;
        if (Guid_IsEqual(provider, ADDR(Net_Dp8SpIpxGuid)) || Guid_IsEqual(provider, ADDR(Net_Dp8SpModemGuid))
            || Guid_IsEqual(provider, ADDR(Net_Dp8SpSerialGuid)))
            without_host = 1;

        hr = (int32_t)COM_CALL(self->peer, PEER_ENUM_HOSTS, &desc, address_host, address_device,
                               0, 0, 0xffffffff, 0, 0xffffffff, 0, &self->search_handle, without_host);
    }

cleanup:
    if (address_host != 0) {
        COM_CALL(address_host, COM_RELEASE);
        address_host = 0;
    }
    if (address_device != 0)
        COM_CALL(address_device, COM_RELEASE);
    return hr;
}

/* If no handle is set, or the cancel call fails, fall back to Session_Reset. */
GAME_FN(0x401710, THISCALL, void, Session_CancelSearch, (Session *self, uint32_t param))
{
    uint32_t handle = self->search_handle;

    if (handle == 0) {
        CALL(Session_Reset, self, param);
        return;
    }

    uint32_t peer = self->peer;
    if ((int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)peer + 0x14), peer, handle, 0) < 0) {
        CALL(Session_Reset, self, param);
    }
}

/* stops searching and forgets the host list */
GAME_FN(0x401750, THISCALL, uint32_t, Session_Reset, (Session *self, uint32_t arg))
{
    CALL(Session_ClearHosts, self);
    self->search_handle = 0;
    self->searching = 0;
    return 0;
}

enum { ADDRESS_DUPLICATE = 0x14 };

/* DPN_APPLICATION_DESC */
typedef struct HostDesc {
    uint32_t size;              /* 0x00 */
    uint32_t flags;             /* 0x04 */
    uint32_t instance[4];       /* 0x08  the fields two announcements are matched by */
    uint32_t application[4];    /* 0x18 */
    uint32_t max_players;       /* 0x28 */
    uint32_t current_players;   /* 0x2c */
    uint32_t name;              /* 0x30  wide string, 0 when there is none */
    uint32_t rest[5];           /* 0x34 */
} HostDesc;
_Static_assert(sizeof(HostDesc) == 0x48, "HostDesc");

/* what DirectPlay hands over for a host that answered */
typedef struct HostAnnounce {
    uint32_t size;              /* 0x00 */
    uint32_t host_address;      /* 0x04  IDirectPlay8Address */
    uint32_t device_address;    /* 0x08  IDirectPlay8Address */
    HostDesc *desc;             /* 0x0c */
} HostAnnounce;

/* adds a host announcement to the session's list: reuses a host that has gone quiet or appends a new one */
GAME_FN(0x401770, THISCALL, uint32_t, Session_AddHost, (Session *self, HostAnnounce *announce)) {
    if (announce->desc->current_players >= announce->desc->max_players)
        return 0;

    uint32_t lock = (uint32_t)self->lock;
    WIN32(EnterCriticalSection, lock);

    SessionHost *end = &self->hosts;
    SessionHost *first = end->next;
    HostDesc *found = announce->desc;

    SessionHost *host = first;
    int matched = 0;
    if (host != end) {
        for (;;) {
            HostDesc *desc = (HostDesc *)host->desc;
            if (found->instance[0] == desc->instance[0] && found->instance[1] == desc->instance[1] &&
                found->instance[2] == desc->instance[2] && found->instance[3] == desc->instance[3]) {
                matched = 1;
                break;
            }
            host = host->next;
            if (host == end)
                break;
        }
    }

    if (!matched) {
        host = first;
        self->hosts_changed = 1;
        int reused = 0;

        if (host != end) {
            while (host->active != 0) {
                host = host->next;
                if (host == end)
                    break;
            }
            if (host != end) {
                uint32_t id = Session_NextHostId + 1;
                Session_NextHostId = id;
                host->id = id;
                reused = 1;
            }
        }

        if (!reused) {
            host = first;
            SessionHost *next = host->next;
            while (next != end) {
                host = next;
                next = host->next;
            }

            SessionHost *fresh = (SessionHost *)CALL(Mem_Alloc, sizeof(SessionHost));
            if (fresh != NULL) {
                for (uint32_t i = 0; i < sizeof(SessionHost) / 4; i++)
                    ((uint32_t *)fresh)[i] = 0;
                uint32_t id = Session_NextHostId + 1;
                Session_NextHostId = id;
                fresh->id = id;
                host->next = fresh;
                host = fresh;
                fresh->next = end;
            } else {
                host->next = NULL;
                /* the original's write through the missing node */
                *(volatile uint32_t *)offsetof(SessionHost, next) = (uint32_t)end;
                return 0;
            }
        }
    }

    if (host->desc != 0) {
        if (((HostDesc *)host->desc)->name != 0) {
            CALL(Mem_Free, ((HostDesc *)host->desc)->name);
            ((HostDesc *)host->desc)->name = 0;
        }
        if (host->desc != 0) {
            CALL(Mem_Free, host->desc);
            host->desc = 0;
        }
    }

    uint32_t address = host->host_address;
    if (address != 0) {
        COM_CALL(address, COM_RELEASE);
        host->host_address = 0;
    }
    address = host->device_address;
    if (address != 0) {
        COM_CALL(address, COM_RELEASE);
        host->device_address = 0;
    }

    address = announce->host_address;
    COM_CALL(address, ADDRESS_DUPLICATE, &host->host_address);
    address = announce->device_address;
    COM_CALL(address, ADDRESS_DUPLICATE, &host->device_address);

    host->desc = CALL(Mem_Alloc, sizeof(HostDesc));
    uint32_t *from = (uint32_t *)announce->desc;
    uint32_t *to = (uint32_t *)host->desc;
    for (uint32_t i = 0; i < sizeof(HostDesc) / 4; i++)
        to[i] = from[i];

    if (announce->desc->name != 0) {
        uint32_t length = CALL(WideStr_Len, announce->desc->name);
        uint32_t name = CALL(Mem_Alloc, length * 2 + 2);
        ((HostDesc *)host->desc)->name = name;
        uint32_t source = announce->desc->name;
        CALL(WideStr_Copy, ((HostDesc *)host->desc)->name, source);
    }

    host->heard_at = WIN32(timeGetTime);
    host->active = 1;
    WIN32(LeaveCriticalSection, lock);

    return 0;
}

/* DPN_PLAYER_INFO */
typedef struct {
    uint32_t size;
    uint32_t flags;
    uint32_t name;
    uint32_t data;
    uint32_t data_size;
    uint32_t player_flags;
} PlayerInfo;
_Static_assert(sizeof(PlayerInfo) == 0x18, "PlayerInfo");

/* DPN_APPLICATION_DESC */
typedef struct {
    uint32_t size;
    uint32_t flags;
    uint32_t instance_guid[4];
    uint32_t app_guid[4];
    uint32_t max_players;
    uint32_t current_players;
    uint32_t session_name;
    uint32_t password;
    uint32_t reserved_data;
    uint32_t reserved_data_size;
    uint32_t app_reserved_data;
    uint32_t app_reserved_data_size;
} HostGame_AppDesc;
_Static_assert(sizeof(HostGame_AppDesc) == 0x48, "AppDesc");

static int Guid_Equals(const uint32_t *left, uint32_t right)
{
    const uint32_t *other = (const uint32_t *)right;
    return left[0] == other[0] && left[1] == other[1] && left[2] == other[2] && left[3] == other[3];
}

/* Hosts a game under the player's name. Returns the HRESULT of the step that failed, or of hosting. */
GAME_FN(0x401970, THISCALL, uint32_t, Session_HostGame, (Session *self))
{
    volatile uint32_t address = 0;
    int32_t hr;
    uint32_t object;
    uint16_t name[0x104];
    PlayerInfo info = {0};
    HostGame_AppDesc desc = {0};

    self->hosting = 1;

    hr = WIN32(CoCreateInstance, ADDR(Net_ClsidDplay8Address), 0, 7, ADDR(Net_IidDplay8Address), &address);
    if (hr < 0)
        goto cleanup;

    object = address;
    hr = COM_CALL(object, ADDRESS_SET_SP, self->provider);
    if (hr < 0)
        goto cleanup;

    if (self->port != 0
        && !Guid_Equals(self->provider, ADDR(Net_Dp8SpIpxGuid))
        && !Guid_Equals(self->provider, ADDR(Net_Dp8SpModemGuid))
        && !Guid_Equals(self->provider, ADDR(Net_Dp8SpSerialGuid))) {
        object = address;
        hr = COM_CALL(object, ADDRESS_ADD_COMPONENT, ADDR(Session_HostAddress), &self->port, 4, 2);
        if (hr < 0)
            goto cleanup;
    }

    CALL(String_AnsiToWideChecked, name, self->player_name, 0x104);

    info.size = sizeof(info);
    info.flags = 1;
    info.name = (uint32_t)name;

    hr = COM_CALL(self->peer, PEER_SET_PEER_INFO, &info, 0, 0, 0x80000000);
    if (hr < 0)
        goto cleanup;

    desc.size = sizeof(desc);
    desc.flags = 0;
    desc.app_guid[0] = self->app_guid[0];
    desc.app_guid[1] = self->app_guid[1];
    desc.app_guid[2] = self->app_guid[2];
    desc.app_guid[3] = self->app_guid[3];
    desc.max_players = self->max_players;
    desc.session_name = (uint32_t)name;

    hr = COM_CALL(self->peer, PEER_HOST, &desc, &address, 1, 0, 0, 0, 1);

cleanup:
    if (address != 0) {
        object = address;
        COM_CALL(object, 8);    /* IUnknown::Release */
    }
    return hr;
}

/* Frees a host's description and releases its two DirectPlay address objects. */
static void Session_FreeHostData(SessionHost *host)
{
    uint8_t *desc = FIELD(uint8_t *, host, 0x00);
    if (desc) {
        uint32_t inner = FIELD(uint32_t, desc, 0x30);
        if (inner) {
            CALL(Mem_Free, inner);
            FIELD(uint32_t, FIELD(uint8_t *, host, 0x00), 0x30) = 0;
        }
        desc = FIELD(uint8_t *, host, 0x00);
        if (desc) {
            CALL(Mem_Free, desc);
            FIELD(uint8_t *, host, 0x00) = NULL;
        }
    }

    if (host->host_address) {
        CALL_STD(FIELD(uint32_t, *(uint32_t *)(uintptr_t)host->host_address, 0x08), host->host_address);  /* Release */
        host->host_address = 0;
    }

    if (host->device_address) {
        CALL_STD(FIELD(uint32_t, *(uint32_t *)(uintptr_t)host->device_address, 0x08), host->device_address);  /* Release */
        host->device_address = 0;
    }
}

/* Frees every host on the session's list. */
GAME_FN(0x401b10, THISCALL, void, Session_ClearHosts, (Session *self)) {
    SessionHost *sentinel = &self->hosts;
    SessionHost *entry = self->hosts.next;

    if (entry == sentinel) {
        self->hosts.next = sentinel;
        return;
    }

    do {
        SessionHost *next = entry->next;

        Session_FreeHostData(entry);
        if (entry) {
            Session_FreeHostData(entry);
            CALL(Mem_Free, entry);
        }

        entry = next;
    } while (entry != sentinel);

    self->hosts.next = sentinel;
}

/* Handles DirectPlay messages that answer the host search or report the join result. */
GAME_FN(0x401c00, STDCALL, uint32_t, Session_OnSearchMessage, (Session *session, uint32_t unused, uint32_t code, uint8_t *data)) {
    if (code == 0xffff0003) {
        if (FIELD(uint32_t, data, 4) == session->search_handle) {
            CALL(Session_Reset, session, session->unknown_34);
        }
    } else if (code == 0xffff0005) {
        session->join_result = FIELD(uint32_t, data, 0xc);
        return 0;
    } else if (code == 0xffff000b) {
        CALL(Session_AddHost, session, data);
        return 0;
    }
    return 0;
}
