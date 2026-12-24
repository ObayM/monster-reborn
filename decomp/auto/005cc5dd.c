#include "../decomp.h"

/* calls the handler with both arguments unless the first is -1 */
GAME_FN(0x5cc5dd, CDECLCALL, void, sub_5cc5dd, (uint32_t first, uint32_t second)) {
    if (first != 0xffffffff) {
        CALL_CDECL(0x5ce57f, first, second);
    }
}
