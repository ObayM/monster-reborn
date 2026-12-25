#include "../decomp.h"

/* returns 1 if the given address is a valid code pointer, 0 otherwise */
GAME_FN(0x5ccde4, CDECLCALL, uint32_t, Memory_IsValidCodePointer, (uint32_t fnptr)) {
    return WIN32(IsBadCodePtr, fnptr) ? 0 : 1;
}
