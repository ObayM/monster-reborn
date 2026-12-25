#include "../decomp.h"

/* the part of a CRT stream this function touches */
typedef struct StreamBuf {
    uint8_t *cursor;   /* 0x00  next byte to write */
    uint32_t count;    /* 0x04 */
    uint8_t *end;      /* 0x08 */
    uint32_t flags;    /* 0x0c  bit 0x01: open for writing, bit 0x40: the byte before the cursor is a pushed back char */
} StreamBuf;

/* writes a character to a CRT stream, with putc-style flag and buffer handling */
GAME_FN(0x5ce57f, CDECLCALL, uint32_t, Stream_PutChar, (uint32_t ch, StreamBuf *stream)) {
    uint32_t flags;

    if (ch == 0xffffffff) goto fail;

    flags = stream->flags;
    if ((flags & 0x01) == 0) {
        if ((flags & 0x80) == 0) goto fail;
        if ((flags & 0x02) != 0) goto fail;
    }

    if (stream->end == 0) {
        CALL(CRT_GetBuf, stream);
    }

    uint8_t *cursor = stream->cursor;
    if (cursor == stream->end) {
        if (stream->count != 0) goto fail;
        stream->cursor = cursor + 1;
    }

    if ((uint8_t)stream->flags & 0x40) {
        stream->cursor -= 1;
        cursor = stream->cursor;
        if (*(uint8_t *)cursor != (uint8_t)ch) {
            stream->cursor = cursor + 1;
            goto fail;
        }
    } else {
        stream->cursor -= 1;
        cursor = stream->cursor;
        *(uint8_t *)cursor = (uint8_t)ch;
    }

    stream->count += 1;
    stream->flags = (stream->flags & 0xffffffef) | 0x01;
    return ch & 0xff;

fail:
    return 0xffffffff;
}
