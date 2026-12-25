#include "../decomp.h"

/* forwards the incoming ECX value and stack argument to Session_CancelSearch and returns 0 */
GAME_FN(0x401330, THISCALL, uint32_t, Session_Close, (uint32_t self, uint32_t object)) {
    CALL(Session_CancelSearch, self, object);
    return 0;
}
