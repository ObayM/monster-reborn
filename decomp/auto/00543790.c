#include "../types/game_file.h"

/* reads a line from an in-memory text buffer into dst (max size-1 chars);
 * returns 0 on line end, 1 at EOF, 2 if truncated, 3 if no cursor */
GAME_FN(0x543790, THISCALL, uint32_t, GameFile_ReadLine, (GameFile *self, char *dst, int32_t size))
{
    char *cursor = self->data;
    if (cursor == NULL)
        return 3;
    if ((uint32_t)cursor >= (uint32_t)self->memory + self->size)
        return 1;

    int32_t count = 0;
    int32_t limit = size - 1;
    if (limit > 0) {
        do {
            char *read = self->data;
            char c = *read;
            if ((c == '\r' && read[1] == '\n') ||
                (uint32_t)read >= (uint32_t)self->memory + self->size) {
                *dst = '\0';
                self->data = self->data + 2;
                return 0;
            }
            *dst = c;
            dst++;
            count++;
            self->data = self->data + 1;
        } while (count < limit);
    }
    *dst = '\0';
    return 2;
}
