#include "../decomp.h"

/* writes a character to a CRT stream, with putc-style flag and buffer handling */
GAME_FN(0x5ce57f, CDECLCALL, uint32_t, Stream_PutChar_5ce57f, (uint32_t ch, uint32_t *stream)) {
    uint32_t flags;
    uint32_t p;

    if (ch == 0xffffffffu)
        goto fail;

    flags = FIELD(uint32_t, stream, 0x0c);
    if ((flags & 0x01u) == 0) {
        if ((flags & 0x80u) == 0)
            goto fail;
        if ((flags & 0x02u) != 0)
            goto fail;
    }

    if (FIELD(uint32_t, stream, 0x08) == 0) {
        CALL_CDECL(0x5cd6e7, stream);
    }

    p = FIELD(uint32_t, stream, 0x00);
    if (p == FIELD(uint32_t, stream, 0x08)) {
        if (FIELD(uint32_t, stream, 0x04) != 0)
            goto fail;
        FIELD(uint32_t, stream, 0x00) = p + 1;
    }

    if ((FIELD(uint8_t, stream, 0x0c) & 0x40u) == 0) {
        FIELD(uint32_t, stream, 0x00) = FIELD(uint32_t, stream, 0x00) - 1;
        p = FIELD(uint32_t, stream, 0x00);
        *(uint8_t *)p = (uint8_t)ch;
    } else {
        FIELD(uint32_t, stream, 0x00) = FIELD(uint32_t, stream, 0x00) - 1;
        p = FIELD(uint32_t, stream, 0x00);
        if (*(uint8_t *)p != (uint8_t)ch) {
            FIELD(uint32_t, stream, 0x00) = p + 1;
            goto fail;
        }
    }

    flags = FIELD(uint32_t, stream, 0x0c);
    FIELD(uint32_t, stream, 0x04) = FIELD(uint32_t, stream, 0x04) + 1;
    FIELD(uint32_t, stream, 0x0c) = (flags & 0xffffffefu) | 0x01u;
    return ch & 0xffu;

fail:
    return 0xffffffffu;
}
