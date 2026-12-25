/* FILE close, seek, read, open */
#include "../types/crt_file.h"

/* fclose: locks the stream, closes it, unlocks; if flag 0x40 is set just clears flags */
GAME_FN(0x5c52ba, CDECLCALL, int32_t, Crt_FClose, (uint32_t stream)) {
    if (FIELD(uint8_t, stream, 0xc) & 0x40) {
        FIELD(uint32_t, stream, 0xc) = 0;
        return -1;
    }
    CALL(CRT_LockFile, stream);
    int32_t result = (int32_t)CALL(Crt_FCloseLocked, stream);
    CALL(CRT_UnlockFile, stream);
    return result;
}

/* the C library's fclose, once the file is locked */
typedef struct CrtFileFields {
    uint8_t pad[0xc];
    uint32_t flags;     /* 0x0c, the status bits live in the low byte */
    uint32_t fd;        /* 0x10 */
    uint8_t pad2[8];
    uint32_t tmpname;   /* 0x1c, a block to give back to Crt_Free */
} CrtFileFields;

GAME_FN(0x5c52eb, CDECLCALL, int, Crt_FCloseLocked, (CrtFileFields *file)) {
    int result = -1;
    if (file->flags & 0x83) {
        result = CALL(Crt_Flush, file);
        CALL(Crt_FreeBuffer, file);
        if ((int)CALL(CRT_Close, file->fd) < 0) {
            result = -1;
        } else if (file->tmpname) {
            CALL(Crt_Free, file->tmpname);
            file->tmpname = 0;
        }
    }
    file->flags = 0;
    return result;
}

/* Locks the stream, formats the output, then updates the stream state and unlocks it */
GAME_FN(0x5c572b, CDECLCALL, int32_t, Output_Printf, (CrtFile *stream, const uint8_t *fmt, uint32_t arg3)) {
    CALL(CRT_LockFile, stream);
    uint32_t state = CALL(Stream_Init, stream);
    int32_t result = (int32_t)CALL(Output_PrintfCore, stream, fmt, STACK_ARGS(uint32_t, 2));
    CALL(CrtFile_Reset, state, stream);
    CALL(CRT_UnlockFile, stream);
    return result;
}

/* fseek with the stream lock held around the real work */
GAME_FN(0x5c5767, CDECLCALL, uint32_t, Crt_FSeek, (CrtFile *stream, int32_t offset, int32_t whence)) {
    CALL(CRT_LockFile, stream);
    uint32_t result = CALL(Crt_FSeekLocked, stream, offset, whence);
    CALL(CRT_UnlockFile, stream);
    return result;
}

/* C runtime fseek(FILE *stream, long offset, int whence) */
GAME_FN(0x5c5793, CDECLCALL, int32_t, Crt_FSeekLocked, (CrtFile *stream, int32_t offset, int32_t whence)) {
    uint32_t flags = stream->flags;
    if ((flags & 0x83) == 0 || (whence != 0 && whence != 1 && whence != 2)) {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x16;
        return -1;
    }
    stream->flags = flags & ~0x10;          /* forget end-of-file */
    if (whence == 1) {
        offset += (int32_t)CALL(Crt_FTellLocked, stream);
        whence = 0;
    }
    CALL(Crt_Flush, stream);
    flags = stream->flags;
    if (flags & 0x80) {
        stream->flags = flags & ~0x03;
    } else if ((flags & 0x01) && (flags & 0x08) && !(flags & 0x400)) {
        stream->buffer_size = 0x200;
    }
    uint32_t result = CALL(Crt_SeekFile, stream->fd, offset, whence);
    return result != 0xffffffff ? 0 : -1;
}

/* ftell with the stream lock held around the real work */
GAME_FN(0x5c5820, CDECLCALL, uint32_t, Crt_FTell, (CrtFile *stream)) {
    CALL(CRT_LockFile, stream);
    uint32_t result = CALL(Crt_FTellLocked, stream);
    CALL(CRT_UnlockFile, stream);
    return result;
}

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

/* CRT wrapper for fread: lock the stream, do the read, unlock it again */
GAME_FN(0x5c59a3, CDECLCALL, uint32_t, Crt_FRead, (uint8_t *buf, uint32_t size, uint32_t count, uint32_t *stream)) {
    CALL(CRT_LockFile, stream);
    uint32_t read = CALL(Crt_FReadLocked, buf, size, count, stream);
    CALL(CRT_UnlockFile, stream);
    return read;
}

/* The C library's fread without the stream lock. */
GAME_FN(0x5c59d2, CDECLCALL, uint32_t, Crt_FReadLocked,
        (uint8_t *dest, uint32_t size, uint32_t count, CrtFile *file)) {
    uint32_t total = size * count;
    if (total == 0) {
        return 0;
    }
    uint32_t remaining = total;
    uint32_t buffer_size = (*(uint16_t *)&file->flags & 0x10c) ? file->buffer_size : 0x1000;
    do {
        uint32_t left;
        if ((*(uint16_t *)&file->flags & 0x10c) && (left = file->count) != 0) {
            uint32_t n = remaining < left ? remaining : left;
            CALL(Memory_MoveBlock, dest, file->next, n);
            remaining -= n;
            file->count -= n;
            file->next += n;
            dest += n;
        } else if (remaining < buffer_size) {
            int32_t c = (int32_t)CALL(Crt_Filbuf, file);
            if (c == -1) {
                return (total - remaining) / size;
            }
            *dest = (uint8_t)c;
            buffer_size = file->buffer_size;
            dest++;
            remaining--;
        } else {
            uint32_t n = remaining;
            if (buffer_size != 0) {
                n = remaining - (remaining % buffer_size);
            }
            int32_t got = (int32_t)CALL(Crt_ReadLocked, file->fd, dest, n);
            if (got == 0) {
                file->flags |= 0x10;
                return (total - remaining) / size;
            }
            if (got == -1) {
                file->flags |= 0x20;
                return (total - remaining) / size;
            }
            remaining -= (uint32_t)got;
            dest += got;
        }
    } while (remaining != 0);
    return count;
}

/* fopen shared: get the locked stream list, open on it, then release the lock */
GAME_FN(0x5c5aba, CDECLCALL, uint32_t, Crt_FOpenShared, (uint32_t path, uint32_t mode, uint32_t shflag)) {
    uint32_t *stream = (uint32_t *)CALL(Crt_GetStream);
    if (stream == NULL) {
        return 0;
    }
    uint32_t file = CALL(Crt_OpenStream, path, mode, shflag, stream);
    CALL(CRT_UnlockFile, stream);
    return file;
}

/* plain fopen: same as the shared one with share flag 0x40 */
GAME_FN(0x5c5aeb, CDECLCALL, uint32_t, Crt_FOpen, (uint32_t path, uint32_t mode)) {
    return CALL(Crt_FOpenShared, path, mode, 0x40);
}

typedef struct StrDesc49 StrDesc49;

struct StrDesc49 {
    char *begin;      /* 0x00 */
    uint32_t length;  /* 0x04 */
    char *end;        /* 0x08 */
    uint32_t tag;     /* 0x0c */
};
_Static_assert(offsetof(StrDesc49, length) == 4 && offsetof(StrDesc49, end) == 8 &&
               offsetof(StrDesc49, tag) == 0xc, "StrDesc49");

/* The C library's sscanf. */
GAME_FN(0x5c5afe, CDECLCALL, uint32_t, Crt_ScanString, (char *string, uint32_t format, uint32_t firstArg)) {
    StrDesc49 desc;

    desc.tag = 0x49;
    desc.end = string;
    desc.begin = string;
    desc.length = CALL(Crt_StrLen, string);
    return CALL(Scan_Input, &desc, format, STACK_ARGS(uint32_t, 2));
}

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
