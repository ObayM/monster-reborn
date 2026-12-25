#include "../types/session.h"

/* stops searching and forgets the host list */
GAME_FN(0x401750, THISCALL, uint32_t, Session_Reset, (Session *self, uint32_t arg))
{
    CALL(Session_ClearHosts, self);
    self->search_handle = 0;
    self->searching = 0;
    return 0;
}
