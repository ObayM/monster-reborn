#include "../decomp.h"

/* malloc, with the program's out-of-memory function called until it gives up */
GAME_FN(0x5c5b44, CDECLCALL, uint32_t, nh_malloc, (uint32_t size, int ask_again)) {
    if (size > 0xffffffe0) return 0;
    for (;;) {
        uint32_t p = CALL(Malloc_5c5b70, size);
        if (p || !ask_again) return p;
        if (!CALL(sub_5cadc4, size)) return 0;
    }
}
