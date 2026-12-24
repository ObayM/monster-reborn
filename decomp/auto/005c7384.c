#include "../decomp.h"

/* forwards two size arguments (0x10000, 0x30000) to another allocator/initializer */
GAME_FN(0x5c7384, CDECLCALL, uint32_t, sub_5c7384, (void)) {
    return CALL_CDECL(0x5cce48, 0x10000, 0x30000);
}
