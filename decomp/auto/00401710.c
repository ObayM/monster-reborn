#include "../types/session.h"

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
