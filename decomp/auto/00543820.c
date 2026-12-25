#include "../types/game_file.h"

/* the copy the compiler wrote out: whole words first, then the rest */
static void CopyBytes(uint32_t dst_addr, uint32_t src_addr, uint32_t n) {
    uint8_t *d = (uint8_t *)(uintptr_t)dst_addr;
    const uint8_t *s = (const uint8_t *)(uintptr_t)src_addr;
    uint32_t dw = n >> 2;
    while (dw != 0) {
        uint32_t w = (uint32_t)s[0]
                   | ((uint32_t)s[1] << 8)
                   | ((uint32_t)s[2] << 16)
                   | ((uint32_t)s[3] << 24);
        d[0] = (uint8_t)w;
        d[1] = (uint8_t)(w >> 8);
        d[2] = (uint8_t)(w >> 16);
        d[3] = (uint8_t)(w >> 24);
        s += 4;
        d += 4;
        dw--;
    }
    uint32_t rem = n & 3;
    while (rem != 0) {
        *d++ = *s++;
        rem--;
    }
}

/* Reads the next CRLF line of the file into out. 3: nothing loaded, 1: at the end. */
GAME_FN(0x543820, THISCALL, uint32_t, GameFile_ReadLineString, (GameFile *self, String *out)) {
    uint32_t at = (uint32_t)self->data;
    if (at == 0)
        return 3;
    uint32_t end = self->size + (uint32_t)self->memory;
    if (at >= end)
        return 1;

    uint32_t count = 0;
    for (;;) {
        uint8_t *next = self->data;
        if (next[0] == '\r' && next[1] == '\n') {
            break;
        }
        if ((uint32_t)self->data >= end)
            break;
        self->data = self->data + 1;
        count++;
    }

    uint32_t line = CALL(Mem_Alloc, count + 1);
    uint32_t src = (uint32_t)self->data - count;
    CopyBytes(line, src, count);
    *(uint8_t *)(line + count) = 0;

    uint32_t length = 0;
    while (((uint8_t *)line)[length] != 0)
        length++;

    if (length > 0xfffffffd)
        CALL(String_ThrowLengthError);

    uint32_t text = (uint32_t)out->text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users != 0 && users != 0xff) {
            if (length == 0) {
                *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
                String_Reset(out);
                goto cleanup;
            }
            goto do_resize;
        }
    }

    if (length == 0) {
        CALL(String_Tidy, out, 1);
        goto cleanup;
    }
    if (out->room > 0x1f || out->room < length) {
        CALL(String_Tidy, out, 1);
        goto do_resize;
    }
    goto do_copy;

do_resize:
    CALL(String_Grow, out, length);
do_copy:
    {
        uint32_t dst = (uint32_t)out->text;
        CopyBytes(dst, line, length);
        out->length = length;
        *(uint8_t *)(dst + length) = 0;
    }

cleanup:
    CALL(Mem_Free, line);
    self->data = self->data + 2;
    return 0;
}
