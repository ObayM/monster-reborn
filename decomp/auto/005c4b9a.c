#include "../decomp.h"

/* calls FUN_005c91c0(first, v) once for each of the `count` variadic stack arguments */
GAME_FN(0x5c4b9a, CDECLCALL, void, sub_5c4b9a, (uint32_t first, int32_t count)) {
    if (count > 0) {
        uint32_t *p = (uint32_t *)&count;
        do {
            p++;
            CALL_CDECL(0x5c91c0, first, *p);
            count--;
        } while (count != 0);
    }
}
