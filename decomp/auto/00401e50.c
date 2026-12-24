#include "../decomp.h"

/* tail-call into 0x540e80 with ECX pointing at the global object at 0x5f2548 */
GAME_FN(0x401e50, CDECLCALL, uint32_t, sub_401e50, (void)) {
    return CALL_THIS(0x540e80, (void *)0x5f2548);
}
