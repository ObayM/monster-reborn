#include "../decomp.h"

/* if the global flag is set, passes the address of its own first stack argument (a va_list-style pointer) to two helpers */
GAME_FN(0x5c0460, CDECLCALL, uint32_t, sub_5c0460_5c0460, (uint32_t first)) {
    if (GAME_VAR(uint8_t, 0xa53878) == 0) {
        return 0;
    }
    CALL_CDECL(0x5c1570, &first);
    CALL_CDECL(0x5c0980, &first);
    return 1;
}
