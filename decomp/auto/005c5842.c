#include "../types/crt_file.h"

/* CRT ftell: the current position of a stream, adjusting for buffered data and text-mode newlines */
GAME_FN(0x5c5842, CDECLCALL, int32_t, Crt_FTellLocked, (CrtFile *stream)) {
    int32_t fd = stream->fd;
    if (stream->count < 0) stream->count = 0;
    int32_t filepos = (int32_t)CALL(Crt_SeekFile, fd, 0, 1);
    if (filepos < 0) return -1;
    uint32_t flags = stream->flags;
    if ((flags & 0x108) == 0) return filepos - stream->count;
    uint8_t *ptr = stream->next;
    uint8_t *base = stream->base;
    int32_t offset = (int32_t)(ptr - base);
    if (flags & 0x03) {
        CrtHandle *handle = &((CrtHandle *)GAME_VAR(uint8_t *, ADDR(Lowio_Blocks) + (fd >> 5) * 4))[fd & 0x1f];
        if (handle->flags & 0x80) {
            for (uint8_t *p = base; p < ptr; p++)
                if (*p == '\n') offset++;
        }
    } else if (!(flags & 0x80)) {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x16;
        return -1;
    }
    if (filepos == 0) return offset;
    if (stream->flags & 0x01) {
        int32_t count = stream->count;
        if (count == 0) {
            offset = 0;
        } else {
            uint32_t buffered = (uint32_t)(ptr - base) + count;
            CrtHandle *handle = &((CrtHandle *)GAME_VAR(uint8_t *, ADDR(Lowio_Blocks) + (fd >> 5) * 4))[fd & 0x1f];
            if (handle->flags & 0x80) {
                int count_newlines;
                if ((int32_t)CALL(Crt_SeekFile, fd, 0, 2) == filepos) {
                    for (uint8_t *p = stream->base, *end = p + buffered; p < end; p++)
                        if (*p == '\n') buffered++;
                    count_newlines = (stream->flags & 0x2000) != 0;
                } else {
                    CALL(Crt_SeekFile, fd, filepos, 0);
                    uint32_t limit = 0x200;
                    uint32_t flags2 = stream->flags;
                    if (buffered > 0x200 || !(flags2 & 0x08) || (flags2 & 0x400)) limit = stream->buffer_size;
                    buffered = limit;
                    handle = &((CrtHandle *)GAME_VAR(uint8_t *, ADDR(Lowio_Blocks) + (fd >> 5) * 4))[fd & 0x1f];
                    count_newlines = (handle->flags & 0x04) != 0;
                }
                if (count_newlines) buffered++;
            }
            filepos -= (int32_t)buffered;
        }
    }
    return offset + filepos;
}
