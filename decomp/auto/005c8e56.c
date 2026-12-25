#include "../decomp.h"

/* converts ASCII digits in a string to their values (0-9) in place and deletes ';' characters */
GAME_FN(0x5c8e56, CDECLCALL, void, Locale_FixGrouping, (char *s)) {
    char c = *s;
    while (c != '\0') {
        if (c < '0' || c > '9') {
            if (c == ';') {
                /* drop it and stay on the same character, the rest moves one up */
                char *p = s;
                do {
                    *p = p[1];
                    p++;
                } while (*p != '\0');
                c = *s;
                continue;
            }
        } else {
            *s = (char)(c - '0');
        }
        s++;
        c = *s;
    }
}
