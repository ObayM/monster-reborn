#include "../decomp.h"

/* calls helper on each element of an array of 16-byte entries */
GAME_FN(0x479230, STDCALL, void, sub_479230, (uint32_t base, uint32_t count, uint32_t arg)) {
    while (count != 0) {
        CALL_CDECL(0x479500, base, arg);
        base += 0x10;
        count--;
    }
}
