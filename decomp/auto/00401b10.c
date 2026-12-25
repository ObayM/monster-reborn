#include "../types/session.h"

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
