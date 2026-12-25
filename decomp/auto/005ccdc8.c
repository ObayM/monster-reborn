#include "../decomp.h"

/* returns nonzero if the given memory range is writable */
GAME_FN(0x5ccdc8, CDECLCALL, uint32_t, Mem_IsWritable, (void *ptr, uint32_t size)) {
    return WIN32(IsBadWritePtr, ptr, size) ? 0 : 1;
}
