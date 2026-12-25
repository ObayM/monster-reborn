#include "../decomp.h"

/* writes a character to a CRT stream, with putc-style flag and buffer handling */
GAME_FN(0x5ce57f, CDECLCALL, uint32_t, Stream_PutChar, (uint32_t ch, uint32_t *stream)) {
    if (ch == 0xffffffffu) goto fail;

    uint32_t flags = FIELD(uint32_t, stream, 0x0c);
    if ((flags & 0x01u) == 0) {
        if ((flags & 0x80u) == 0) goto fail;
        if ((flags & 0x02u) != 0) goto fail;
    }

    if (FIELD(uint32_t, stream, 0x08) == 0) {
        CALL(CRT_GetBuf, stream);
    }

    uint32_t cursor = FIELD(uint32_t, stream, 0x00);
    if (cursor == FIELD(uint32_t, stream, 0x08)) {
        if (FIELD(uint32_t, stream, 0x04) != 0) goto fail;
        FIELD(uint32_t, stream, 0x00) = cursor + 1;
    }

    if ((FIELD(uint8_t, stream, 0x0c) & 0x40u) == 0) {
        FIELD(uint32_t, stream, 0x00) -= 1;
        cursor = FIELD(uint32_t, stream, 0x00);
        *(uint8_t *)cursor = (uint8_t)ch;
    } else {
        FIELD(uint32_t, stream, 0x00) -= 1;
        cursor = FIELD(uint32_t, stream, 0x00);
        if (*(uint8_t *)cursor != (uint8_t)ch) {
            FIELD(uint32_t, stream, 0x00) = cursor + 1;
            goto fail;
        }
    }

    FIELD(uint32_t, stream, 0x04) += 1;
    flags = FIELD(uint32_t, stream, 0x0c);
    FIELD(uint32_t, stream, 0x0c) = (flags & 0xffffffefu) | 0x01u;
    return ch & 0xffu;

fail:
    return 0xffffffffu;
}
