#include "../types/crt_file.h"

/* The C library's fputc once the buffer can't simply take the character: sets the stream up and flushes it. */
GAME_FN(0x5c7b7e, CDECLCALL, uint32_t, CRT_Fputc, (uint32_t c, CrtFile *file)) {
    uint32_t flags = file->flags;
    uint32_t fd = file->fd;
    uint32_t ch = c;
    uint32_t written = 0;
    int32_t pending;

    if ((flags & 0x82) == 0 || (flags & CRT_FILE_STRING) != 0) {
        file->flags = flags | 0x20;
        return 0xffffffff;
    }

    if (flags & CRT_FILE_READ) {
        file->count = 0;
        if ((flags & 0x10) == 0) {
            file->flags = flags | 0x20;
            return 0xffffffff;
        }
        file->next = file->base;
        file->flags = flags & ~(uint32_t)CRT_FILE_READ;
    }

    flags = file->flags;
    file->count = 0;
    flags = (flags & ~0x10u) | CRT_FILE_WRITE;
    file->flags = flags;

    if ((flags & 0x10c) == 0) {
        /* stdout and stderr stay unbuffered on a console */
        int console = 0;
        if (file == (CrtFile *)Stdio_Files + 1 || file == (CrtFile *)Stdio_Files + 2) {
            if (CALL(CRT_FdIsDevice, fd) != 0) {
                console = 1;
            }
        }
        if (!console) {
            CALL(CRT_GetBuf, file);
        }
    }

    if ((file->flags & 0x108) == 0) {
        pending = 1;
        written = CALL(Crt_WriteFile, fd, &ch, 1);
    } else {
        uint8_t *base = file->base;
        pending = (int32_t)(file->next - base);
        file->next = base + 1;
        file->count = file->buffer_size - 1;

        if (pending > 0) {
            written = CALL(Crt_WriteFile, fd, base, pending);
        } else {
            uint32_t handle;
            if (fd == 0xffffffff) {
                handle = ADDR(Stdio_ConsoleFile);
            } else {
                int32_t block = (int32_t)fd >> 5;
                handle = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + (uint32_t)block * 4) + (fd & 0x1f) * 0x24;
            }
            /* append mode: move to the end first */
            if (GAME_VAR(uint8_t, handle + offsetof(CrtHandle, flags)) & 0x20) {
                CALL(Crt_SeekFile, fd, 0, 2);
            }
        }

        *file->base = (uint8_t)ch;
    }

    if (written == (uint32_t)pending) {
        return ch & 0xff;
    }

    file->flags |= 0x20;
    return 0xffffffff;
}
