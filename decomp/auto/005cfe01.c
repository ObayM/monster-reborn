#include "../decomp.h"

/* duplicates a NUL-terminated string into newly allocated memory, returning NULL on failure */
GAME_FN(0x5cfe01, CDECLCALL, uint32_t, Str_Duplicate_5cfe01, (const char *src)) {
    if (src != NULL) {
        uint32_t len = CALL_CDECL(0x5c6070, src);
        uint32_t mem = CALL_CDECL(0x5c5b32, len + 1);
        if (mem != 0) {
            return CALL_CDECL(0x5c91b0, mem, src);
        }
    }
    return 0;
}
