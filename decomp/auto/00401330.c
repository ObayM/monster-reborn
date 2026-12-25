#include "../decomp.h"

/* forwards the incoming ECX value and stack argument to Session_CancelSearch and returns 0 */
GAME_FN(0x401330, THISCALL, uint32_t, Session_Close, (uint32_t this_, uint32_t obj)) {
    CALL(Session_CancelSearch, this_, obj);
    return 0;
}
