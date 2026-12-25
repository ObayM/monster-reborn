#include "../decomp.h"

/* reads a line from an in-memory text buffer into dst (max size-1 chars);
 * returns 0 on line end, 1 at EOF, 2 if truncated, 3 if no cursor */
GAME_FN(0x543790, THISCALL, uint32_t, GameFile_ReadLine, (uint32_t self, char *dst, int32_t size))
{
    char *cursor = FIELD(char *, self, 0x10);
    if (cursor == NULL) {
        return 3;
    }
    if ((uint32_t)cursor >= FIELD(uint32_t, self, 8) + FIELD(uint32_t, self, 0xc)) {
        return 1;
    }
    int32_t count = 0;
    int32_t limit = size - 1;
    if (limit > 0) {
        do {
            char *p = FIELD(char *, self, 0x10);
            char c = *p;
            if ((c == '\r' && p[1] == '\n') ||
                (uint32_t)p >= FIELD(uint32_t, self, 8) + FIELD(uint32_t, self, 0xc)) {
                *dst = '\0';
                FIELD(uint32_t, self, 0x10) = FIELD(uint32_t, self, 0x10) + 2;
                return 0;
            }
            *dst = c;
            dst++;
            count++;
            FIELD(uint32_t, self, 0x10) = FIELD(uint32_t, self, 0x10) + 1;
        } while (count < limit);
    }
    *dst = '\0';
    return 2;
}
