#include "../decomp.h"

/* forwards the incoming ECX value and stack argument to 0x401710 and returns 0 */
GAME_FN(0x401330, THISCALL, uint32_t, sub_401330, (uint32_t this_, uint32_t obj)) {
    CALL_THIS(0x401710, this_, obj);
    return 0;
}
