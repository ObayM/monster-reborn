#include "../decomp.h"

/* malloc, with the program's out-of-memory function called until it gives up */
GAME_FN(0x5c5b44, CDECLCALL, uint32_t, Crt_MallocRetry, (uint32_t size, int ask_again)) {
    if (size > 0xffffffe0) return 0;
    for (;;) {
        uint32_t block = CALL(Heap_Allocate, size);
        if (block || !ask_again) return block;
        if (!CALL(Heap_CallNewHandler, size)) return 0;
    }
}
