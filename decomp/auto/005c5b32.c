#include "../decomp.h"

/* the C library's malloc */
GAME_FN(0x5c5b32, CDECLCALL, uint32_t, malloc_5c5b32, (uint32_t size)) {
    return CALL_CDECL(0x5c5b44, size, GAME_VAR(uint32_t, 0xa53b4c));
}
