#include "../decomp.h"

/* returns nonzero if the memory range is readable */
GAME_FN(0x5ccdac, CDECLCALL, uint32_t, Memory_IsReadable, (void *ptr, uint32_t size)) {
    return WIN32(IsBadReadPtr, ptr, size) ? 0 : 1;
}
