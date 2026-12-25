#include "../decomp.h"

/* the C library's malloc */
GAME_FN(0x5c5b32, CDECLCALL, uint32_t, Crt_Malloc, (uint32_t size)) {
    return CALL(Crt_MallocRetry, size, Heap_NewMode);
}
