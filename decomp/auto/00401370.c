#include "../pixels.h"
#include "../types/session.h"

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
