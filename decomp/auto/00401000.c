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
