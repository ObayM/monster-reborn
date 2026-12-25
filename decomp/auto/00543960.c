#include "../types/game_file.h"

/* reads lines from a stream (vtable+0x38) into a pool buffer, appending until a line
   ends in '"', then copies/strips the quoted text into out; returns 0 on success, 1 on END/failure */
GAME_FN(0x543960, THISCALL, uint32_t, GameFile_ReadQuoted, (GameFile *self, char *out, uint32_t size)) {
    SharedBuffer buffer;
    uint32_t append;   /* lstrcpyA for the first piece, lstrcatA afterwards */
    uint32_t piece;    /* what to append: the first line without its quote, then each whole line */
    uint32_t vtbl;

    buffer.data = NULL;
    buffer.owns = 0;
    buffer.size = 0;
    buffer.next = NULL;
    buffer.prev = NULL;
    buffer.vtbl = ADDR(SharedBuffer_Vtable);
    CALL(SharedBuffer_Release, &buffer);

    buffer.size = size;
    buffer.data = (uint8_t *)CALL(Mem_Alloc, size);
    buffer.owns = 1;
    buffer.prev = &buffer;
    buffer.next = &buffer;
    WIN32(lstrcpyA, out, (const char *)ADDR(String_Blank));

    vtbl = *(uint32_t *)self;
    if (CALL_THIS(*(uint32_t *)(vtbl + GAMEFILE_READ_LINE), self, buffer.data, 0x100) != 0) {
        buffer.vtbl = ADDR(SharedBuffer_Vtable);
        CALL(SharedBuffer_Release, &buffer);
        return 1;
    }
    if (WIN32(lstrcmpA, buffer.data, (const char *)STR(0x5eca6c, "\"END\"")) == 0) {
        buffer.vtbl = ADDR(SharedBuffer_Vtable);
        CALL(SharedBuffer_Release, &buffer);
        return 1;
    }

    /* the first line goes to out without its opening quote */
    append = (uint32_t)IMPORT(lstrcpyA);
    piece = (uint32_t)(buffer.data + 1);

    for (;;) {
        uint32_t len;
        uint8_t last;

        CALL_STD(append, out, (const char *)piece);

        len = 0;
        while (out[len] != '\0')
            len++;
        last = out[len - 1];

        if (last == '"') {
            uint32_t length = WIN32(lstrlenA, out);
            out[length - 1] = '\0';

            /* drop the buffer: free it when nothing else uses it, else take it out of the sharing ring */
            {
                SharedBuffer *next = buffer.next;
                buffer.vtbl = ADDR(SharedBuffer_Vtable);
                if (next != NULL) {
                    if (next == &buffer) {
                        CALL(Mem_Free, buffer.data);
                    } else {
                        next->prev = buffer.prev;
                        buffer.prev->next = buffer.next;
                    }
                }
            }
            return 0;
        }

        vtbl = *(uint32_t *)self;
        if (CALL_THIS(*(uint32_t *)(vtbl + GAMEFILE_READ_LINE), self, buffer.data, 0x100) != 0) {
            SharedBuffer *next = buffer.next;
            buffer.vtbl = ADDR(SharedBuffer_Vtable);
            if (next != NULL) {
                if (next == &buffer) {
                    CALL(Mem_Free, buffer.data);
                    return 1;
                }
                next->prev = buffer.prev;
                buffer.prev->next = buffer.next;
            }
            return 1;
        }

        append = (uint32_t)IMPORT(lstrcatA);
        CALL_STD(append, out, (const char *)ADDR(Text_Newline));
        piece = (uint32_t)buffer.data;
    }
}
