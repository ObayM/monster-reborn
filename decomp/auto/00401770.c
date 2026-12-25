#include "../pixels.h"
#include "../types/session.h"

/* a method of a COM object */
#define COM_CALL(object, slot, ...) CALL_STD(FIELD(uint32_t, FIELD(uint32_t, object, 0), slot), object, ##__VA_ARGS__)

enum { COM_RELEASE = 0x08, ADDRESS_DUPLICATE = 0x14 };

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
