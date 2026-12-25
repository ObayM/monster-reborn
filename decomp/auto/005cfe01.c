#include "../decomp.h"

/* duplicates a NUL-terminated string into newly allocated memory, returning NULL on failure */
GAME_FN(0x5cfe01, CDECLCALL, uint32_t, Str_Duplicate, (const char *src)) {
    if (src != NULL) {
        uint32_t len = CALL(strlen_5c6070, src);
        uint32_t mem = CALL(malloc_5c5b32, len + 1);
        if (mem != 0) {
            return CALL(strcpy_5c91b0, mem, src);
        }
    }
    return 0;
}
