#include "../decomp.h"

/* duplicates a NUL-terminated string into newly allocated memory, returning NULL on failure */
GAME_FN(0x5cfe01, CDECLCALL, uint32_t, Crt_StrDuplicate, (const char *src)) {
    if (src == NULL) return 0;

    uint32_t len = CALL(Crt_StrLen, src);
    uint32_t copy = CALL(Crt_Malloc, len + 1);
    if (copy == 0) return 0;

    return CALL(Crt_StrCopy, copy, src);
}
