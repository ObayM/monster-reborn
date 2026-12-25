#include "../decomp.h"

/* duplicates a NUL-terminated string into newly allocated memory, returning NULL on failure */
GAME_FN(0x5cfe01, CDECLCALL, uint32_t, Crt_StrDuplicate, (const char *src)) {
    if (src != NULL) {
        uint32_t len = CALL(Crt_StrLen, src);
        uint32_t mem = CALL(Crt_Malloc, len + 1);
        if (mem != 0) {
            return CALL(Crt_StrCopy, mem, src);
        }
    }
    return 0;
}
