#include "../decomp.h"

/* the C library's strchr */
GAME_FN(0x5cfe40, CDECLCALL, const char *, Crt_StrFindChar, (const char *text, char c)) {
    for (;; text++) {
        if (*text == c) return text;
        if (*text == 0) return 0;
    }
}
