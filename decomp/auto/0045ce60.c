#include "../decomp.h"

/* wrapper that invokes the callback/dispatcher at 0x5c387c with pointer 0x45ce70 */
GAME_FN(0x45ce60, CDECLCALL, uint32_t, sub_45ce60, (void)) {
    return CALL_CDECL(0x5c387c, 0x45ce70);
}
