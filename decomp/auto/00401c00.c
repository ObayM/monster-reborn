#include "../types/session.h"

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
