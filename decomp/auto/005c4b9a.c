#include "../decomp.h"

/* calls Crt_StrAppend(dest, string) once for each of the `count` variadic stack arguments */
GAME_FN(0x5c4b9a, CDECLCALL, void, Locale_ConcatStrings, (uint8_t *dest, int32_t count)) {
    if (count > 0) {
        uint32_t *arg = STACK_ARGS(uint32_t, 1);
        do {
            arg++;
            CALL(Crt_StrAppend, dest, *arg);
        } while (--count);
    }
}
