#include "../decomp.h"

/* the C library's strchr */
GAME_FN(0x5cfe40, CDECLCALL, const char *, strchr_5cfe40, (const char *text, char c)) {
    for (;; text++) {
        if (*text == c) return text;
        if (!*text) return 0;
    }
}
