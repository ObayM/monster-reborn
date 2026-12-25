#include "../pixels.h"
#include "../types/session.h"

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
