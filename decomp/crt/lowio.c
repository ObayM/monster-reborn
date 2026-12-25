/* File descriptors and opening */
#include "../types/crt_file.h"

/* The C library's _lseek without the lock: moves the file position and clears the end of file flag. */
GAME_FN(0x5cb3e6, CDECLCALL, int32_t, Crt_SeekFileUnlocked, (uint32_t fd, int32_t offset, uint32_t origin)) {
    uint32_t os_handle = CALL(CRT_GetOsHandle, fd);
    uint32_t position;
    uint32_t error;
    if (os_handle == 0xffffffff) {
        FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;
        return -1;
    }
    position = WIN32(SetFilePointer, os_handle, offset, 0, origin);
    if (position == 0xffffffff) {
        error = WIN32(GetLastError);
    } else {
        error = 0;
    }
    if (error == 0) {
        uint32_t block = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
        FIELD(uint8_t, block, (fd & 0x1f) * sizeof(CrtHandle) + offsetof(CrtHandle, flags)) &= 0xfd;
        return (int32_t)position;
    }
    CALL(Errno_MapOsError, error);
    return -1;
}

/* The C library's _ioinit: makes the descriptor table, takes over inherited handles and sets up 0, 1 and 2. */
GAME_FN(0x5cb459, CDECLCALL, uint32_t, Crt_IoInit, (void)) {
    uint8_t startup[0x44];
    uint32_t block, next, *slot;
    int32_t count, i;
    uint8_t *flags;
    uint32_t os_handles;
    int32_t fd;

    block = CALL(Crt_Malloc, 0x480);
    if (block == 0) {
        CALL(Crt_FatalExit, 0x1b);
    }
    Lowio_Blocks = block;
    Lowio_HandleCount = 0x20;
    while (block < Lowio_Blocks + 0x480) {
        CrtHandle *handle = (CrtHandle *)block;
        handle->flags = 0;
        handle->os_handle |= 0xffffffff;
        handle->lock_ready = 0;
        handle->pipe_char = 10;
        block += sizeof(CrtHandle);
    }

    WIN32(GetStartupInfoA, (uint32_t)startup);

    if (FIELD(uint16_t, startup, 0x32) != 0 && FIELD(uint32_t, startup, 0x34) != 0) {
        uint32_t inherit = FIELD(uint32_t, startup, 0x34);
        count = FIELD(int32_t, inherit, 0);
        flags = (uint8_t *)(inherit + 4);
        os_handles = (uint32_t)flags + count;
        if (count >= 0x800) {
            count = 0x800;
        }
        if ((int32_t)Lowio_HandleCount < count) {
            slot = Lowio_Handles;
            for (;;) {
                next = CALL(Crt_Malloc, 0x480);
                if (next == 0) {
                    count = (int32_t)Lowio_HandleCount;
                    break;
                }
                Lowio_HandleCount += 0x20;
                *slot = next;
                while (next < *slot + 0x480) {
                    CrtHandle *handle = (CrtHandle *)next;
                    handle->flags = 0;
                    handle->os_handle |= 0xffffffff;
                    handle->lock_ready = 0;
                    handle->pipe_char = 10;
                    next += sizeof(CrtHandle);
                }
                slot++;
                if (!((int32_t)Lowio_HandleCount < count)) {
                    break;
                }
            }
        }
        fd = 0;
        if (count > 0) {
            do {
                uint32_t os_handle = FIELD(uint32_t, os_handles, 0);
                if (os_handle != 0xffffffff && (*flags & 1) && ((*flags & 8) || WIN32(GetFileType, os_handle) != 0)) {
                    uint32_t table = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((fd >> 5) * 4));
                    CrtHandle *handle = (CrtHandle *)(table + (fd & 0x1f) * sizeof(CrtHandle));
                    handle->os_handle = FIELD(uint32_t, os_handles, 0);
                    handle->flags = *flags;
                }
                os_handles += 4;
                fd++;
                flags++;
            } while (fd < count);
        }
    }

    for (i = 0; i < 3; i++) {
        CrtHandle *handle = (CrtHandle *)(Lowio_Blocks + i * sizeof(CrtHandle));
        if (handle->os_handle == 0xffffffff) {
            uint32_t os_handle, type, which;
            handle->flags = 0x81;
            if (i == 0) {
                which = 0xfffffff6;
            } else {
                which = (i != 1) ? 0xfffffff4 : 0xfffffff5;
            }
            os_handle = WIN32(GetStdHandle, which);
            if (os_handle != 0xffffffff) {
                type = WIN32(GetFileType, os_handle);
                if (type != 0) {
                    type &= 0xff;
                    handle->os_handle = os_handle;
                    if (type != 2) {
                        if (type == 3) {
                            handle->flags |= 8;
                        }
                        continue;
                    }
                }
            }
            handle->flags |= 0x40;
        } else {
            handle->flags |= 0x80;
        }
    }
    return WIN32(SetHandleCount, Lowio_HandleCount);
}

/* C runtime _filbuf: refill a FILE buffer and return the next byte, or -1 on EOF/error */
GAME_FN(0x5cb615, CDECLCALL, uint32_t, Crt_Filbuf, (uint32_t *fp)) {
    uint32_t flags = fp[3];
    if ((flags & 0x83) == 0 || (flags & 0x40) != 0) {
        return 0xffffffffu;
    }
    if ((flags & 2) != 0) {
        fp[3] = flags | 0x20;
        return 0xffffffffu;
    }

    fp[3] = flags | 1;
    if ((flags & 0x10c) == 0) {
        CALL(CRT_GetBuf, fp);
    } else {
        fp[0] = fp[2];
    }

    uint32_t count = CALL(Crt_ReadLocked, fp[4], fp[2], fp[6]);
    fp[1] = count;
    if (count != 0 && count != 0xffffffffu) {
        if ((fp[3] & 0x82) == 0) {
            uint32_t fd = fp[4];
            uint32_t saved_flags = fp[3];
            uint8_t *entry = fd == 0xffffffffu ? (uint8_t *)ADDR(Stdio_ConsoleFile)
                : (uint8_t *)(GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4) + (fd & 0x1f) * 0x24);
            if ((entry[4] & 0x82) == 0x82) {
                fp[3] = saved_flags | 0x2000;
            }
        }
        if (fp[6] == 0x200 && (fp[3] & 8) != 0 && (fp[3] & 0x400) == 0) {
            fp[6] = 0x1000;
        }

        uint8_t *next = (uint8_t *)fp[0];
        fp[1] = count - 1;
        uint32_t ch = *next;
        fp[0] = (uint32_t)(next + 1);
        return ch;
    }

    fp[3] |= (count != 0 ? 0x20u : 0x10u);    /* 0x10 EOF, 0x20 error */
    fp[1] = 0;
    return 0xffffffffu;
}

/* CRT-style wrapper: validates fd, locks it, calls the inner worker (e.g. _write/_read nolock), unlocks */
GAME_FN(0x5cb6f1, CDECLCALL, uint32_t, Crt_ReadLocked, (uint32_t fd, char *buf, uint32_t count)) {
    if (fd < Lowio_HandleCount) {
        uint8_t *entry = (uint8_t *)GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
        if (FIELD(uint8_t, entry, 4 + (fd & 0x1f) * 0x24) & 1) {
            uint32_t result;
            CALL(CRT_LockIndexed, fd);
            result = CALL(CRT_Read, fd, buf, count);
            CALL(CRT_LeaveLock, fd);
            return result;
        }
    }
    FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;
    FIELD(uint32_t, CALL(Crt_GetDosErrnoPtr), 0) = 0;
    return 0xffffffff;
}

static inline CrtHandle *HandleAt(const uint32_t *block, uint32_t offset) {
    return (CrtHandle *)(*block + offset);
}

/* The C library's _read without the lock: reads from a descriptor, turning CR LF into LF in text mode. */
GAME_FN(0x5cb756, CDECLCALL, int32_t, CRT_Read, (int32_t fd, char *buf, uint32_t count)) {
    uint32_t bytes_read;
    uint32_t total = 0;
    char *dest = buf;

    if (count == 0) {
        return 0;
    }
    uint32_t *block = (uint32_t *)&Lowio_Blocks + (fd >> 5);
    uint32_t offset = (uint32_t)(fd & 0x1f) * sizeof(CrtHandle);
    uint8_t flags = HandleAt(block, offset)->flags;
    if (flags & 2) {
        return 0;
    }
    char *read_at = buf;
    /* a byte held back from the previous read goes first */
    if ((flags & 0x48) && FIELD(uint8_t, *block, offset + offsetof(CrtHandle, pipe_char)) != 10) {
        char held = (char)FIELD(uint8_t, *block, offset + offsetof(CrtHandle, pipe_char));
        count--;
        *buf = held;
        read_at = buf + 1;
        total = 1;
        HandleAt(block, offset)->pipe_char = 10;
    }
    if (WIN32(ReadFile, HandleAt(block, offset)->os_handle, read_at, count, &bytes_read, 0) == 0) {
        uint32_t error = WIN32(GetLastError);
        if (error == 5) {
            FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;
            FIELD(uint32_t, CALL(Crt_GetDosErrnoPtr), 0) = 5;
        } else {
            if (error == 0x6d) {
                return 0;
            }
            CALL(Errno_MapOsError, error);
        }
        return -1;
    }
    total += bytes_read;
    flags = HandleAt(block, offset)->flags;
    if (!(flags & 0x80)) {
        return (int32_t)total;
    }
    if (bytes_read != 0 && *buf == '\n') {
        flags |= 4;
    } else {
        flags &= 0xfb;
    }
    HandleAt(block, offset)->flags = flags;

    char *src = buf;
    char *end = buf + total;
    if (src < end) {
        do {
            char ch = *src;
            if (ch == 0x1a) {
                /* ctrl-z ends the file, unless this is a device */
                uint8_t now = HandleAt(block, offset)->flags;
                if (!(now & 0x40)) {
                    HandleAt(block, offset)->flags = now | 2;
                }
                break;
            }
            if (ch == '\r') {
                if (src < end - 1) {
                    if (src[1] == '\n') {
                        src += 2;
                        *dest++ = '\n';
                    } else {
                        *dest++ = '\r';
                        src++;
                    }
                } else {
                    /* a CR at the very end: read one more byte to see what follows */
                    char next;
                    src++;
                    if ((WIN32(ReadFile, HandleAt(block, offset)->os_handle, &next, 1, &bytes_read, 0) == 0
                         && WIN32(GetLastError) != 0) || bytes_read == 0) {
                        *dest++ = '\r';
                    } else if ((HandleAt(block, offset)->flags & 0x48) == 0) {
                        if (dest == buf && next == '\n') {
                            *dest++ = '\n';
                        } else {
                            CALL(Crt_SeekFileUnlocked, fd, 0xffffffff, 1);
                            if (next != '\n') {
                                *dest++ = '\r';
                            }
                        }
                    } else {
                        if (next == '\n') {
                            *dest++ = '\n';
                        } else {
                            *dest++ = '\r';
                            HandleAt(block, offset)->pipe_char = (uint8_t)next;
                        }
                    }
                }
            } else {
                *dest++ = ch;
                src++;
            }
        } while (src < end);
    }
    return (int32_t)(dest - buf);
}

/* The C library's _openfile: opens the file as the fopen mode says and sets the stream up. */
GAME_FN(0x5cb92f, CDECLCALL, uint32_t *, Crt_OpenStream,
        (uint32_t path, const char *mode, uint32_t share, uint32_t *stream)) {
    uint32_t stream_flags = Crt_StreamShareFlags;
    uint32_t open_flags;
    char c = *mode;

    if (c == 'a') {
        open_flags = 0x109;
        stream_flags |= CRT_FILE_WRITE;
    } else if (c == 'r') {
        open_flags = 0;
        stream_flags |= CRT_FILE_READ;
    } else if (c == 'w') {
        open_flags = 0x301;
        stream_flags |= CRT_FILE_WRITE;
    } else {
        return NULL;
    }

    uint32_t valid = 1;
    int32_t access_set = 0;
    int32_t commit_set = 0;
    for (;;) {
        c = *++mode;
        if (c == 0 || valid == 0) {
            break;
        }
        switch (c) {
        case 'T':
            if (open_flags & 0x1000) {
                goto invalid;
            }
            open_flags |= 0x1000;
            break;
        case '+':
            if (open_flags & 2) {
                goto invalid;
            }
            open_flags = (open_flags & 0xfffffffe) | 2;
            stream_flags = (stream_flags & 0xfffffffc) | 0x80;
            break;
        case 'D':
            if (open_flags & 0x40) {
                goto invalid;
            }
            open_flags |= 0x40;
            break;
        case 'R':
            if (access_set) {
                goto invalid;
            }
            access_set = 1;
            open_flags |= 0x10;
            break;
        case 'S':
            if (access_set) {
                goto invalid;
            }
            access_set = 1;
            open_flags |= 0x20;
            break;
        case 'b':
            if (open_flags & 0xc000) {
                goto invalid;
            }
            open_flags |= 0x8000;
            break;
        case 'c':
            if (commit_set) {
                goto invalid;
            }
            commit_set = 1;
            stream_flags |= 0x4000;
            break;
        case 'n':
            if (commit_set) {
                goto invalid;
            }
            commit_set = 1;
            stream_flags &= 0xffffbfff;
            break;
        case 't':
            if (open_flags & 0xc000) {
                goto invalid;
            }
            open_flags |= 0x4000;
            break;
        default:
        invalid:
            valid = 0;
            break;
        }
    }

    int32_t fd = (int32_t)CALL(CRT_OpenFile, path, open_flags, share, 0x1a4);
    if (fd < 0) {
        return NULL;
    }
    Crt_OpenStreamCount++;
    CrtFile *file = (CrtFile *)stream;
    file->flags = stream_flags;
    file->count = 0;
    file->next = NULL;
    file->base = NULL;
    file->temp_name = NULL;
    file->fd = fd;
    return stream;
}

/* find a free FILE stream slot (_getstream), allocating a new one if needed; returns locked stream or NULL */
GAME_FN(0x5cba9f, CDECLCALL, uint32_t, Crt_GetStream, (void)) {
    uint32_t stream = 0;

    CALL(Crt_Lock, 2);
    for (int32_t i = 0; i < Stdio_StreamCount; i++) {
        uint32_t entry = ((uint32_t *)Stdio_Streams)[i];
        if (entry == 0) {
            FIELD(uint32_t, Stdio_Streams, 4 * i) = CALL(Crt_Malloc, 0x38);
            entry = ((uint32_t *)Stdio_Streams)[i];
            if (entry == 0)
                break;
            WIN32(InitializeCriticalSection, entry + 0x20);
            entry = ((uint32_t *)Stdio_Streams)[i];
            WIN32(EnterCriticalSection, entry + 0x20);
            stream = ((uint32_t *)Stdio_Streams)[i];
            break;
        }
        if ((FIELD(uint8_t, entry, 0xc) & 0x83) == 0) {
            CALL(Crt_LockEntry, i, entry);
            entry = ((uint32_t *)Stdio_Streams)[i];
            if ((FIELD(uint8_t, entry, 0xc) & 0x83) == 0) {
                stream = ((uint32_t *)Stdio_Streams)[i];
                break;
            }
            CALL(Crt_UnlockEntry, i, entry);
        }
    }
    if (stream != 0) {
        FIELD(uint32_t, stream, 0x10) |= 0xffffffff;
        FIELD(uint32_t, stream, 0x4) = 0;
        FIELD(uint32_t, stream, 0xc) = 0;
        FIELD(uint32_t, stream, 0x8) = 0;
        FIELD(uint32_t, stream, 0x0) = 0;
        FIELD(uint32_t, stream, 0x1c) = 0;
    }
    CALL(Crt_Unlock, 2);
    return stream;
}

/* Locks the indexed table entry, invokes the handler, then releases the lock. */
GAME_FN(0x5cd4f7, CDECLCALL, uint32_t, Crt_WriteFile, (uint32_t fd, char *buf, uint32_t count)) {
    if (fd >= Lowio_HandleCount) {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
        *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
        return 0xffffffff;
    }
    uint32_t block = (&Lowio_Blocks)[(int32_t)fd >> 5];
    if (!(FIELD(uint8_t, (uint8_t *)block + (fd & 0x1f) * 0x24, 4) & 1)) {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
        *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
        return 0xffffffff;
    }
    uint32_t result;
    CALL(CRT_LockIndexed, fd);
    result = CALL(Crt_WriteFileUnlocked, fd, buf, count);
    CALL(CRT_LeaveLock, fd);
    return result;
}

/* what the CRT keeps about an open file, in blocks of 32 */
typedef struct {
    uint32_t handle;
    uint8_t flags;              /* 0x20 append, 0x40 a device, 0x80 text mode */
    uint8_t unknown5[0x1f];
} LowioFile;
_Static_assert(sizeof(LowioFile) == 0x24, "LowioFile");

/* CRT _write: writes to an fd table entry, with text-mode LF->CRLF translation,
    append seek and Ctrl-Z EOF handling */
GAME_FN(0x5cd55c, CDECLCALL, int32_t, Crt_WriteFileUnlocked, (uint32_t fd, char *buf, uint32_t count))
{
    uint32_t total = 0;
    uint32_t added = 0;
    uint32_t written;
    uint32_t error;
    char translated[0x401];
    LowioFile **block;
    uint32_t index;

    if (count == 0)
        return 0;

    block = &((LowioFile **)ADDR(Lowio_Blocks))[(int32_t)fd >> 5];
    index = fd & 0x1f;

    if ((*block)[index].flags & 0x20)
        CALL(Crt_SeekFileUnlocked, fd, 0, 2);

    {
        LowioFile *entry = *block + index;
        if (!(entry->flags & 0x80)) {
            if (!WIN32(WriteFile, entry->handle, buf, count, &written, 0)) {
                error = WIN32(GetLastError);
            } else {
                error = 0;
                total = written;
            }
        } else {
            char *cursor = buf;
            error = 0;
            for (;;) {
                char *out = translated;
                uint32_t len;
                uint32_t handle;
                while (count > (uint32_t)(cursor - buf)) {
                    char c = *cursor++;
                    if (c == '\n') {
                        added++;
                        *out++ = '\r';
                    }
                    *out++ = c;
                    if ((int32_t)(out - translated) >= 0x400)
                        break;
                }
                len = (uint32_t)(out - translated);
                handle = (*block)[index].handle;
                if (!WIN32(WriteFile, handle, translated, len, &written, 0)) {
                    error = WIN32(GetLastError);
                    break;
                }
                total += written;
                if ((int32_t)written < (int32_t)len)
                    break;
                if (count <= (uint32_t)(cursor - buf))
                    break;
            }
        }
    }

    /* the added carriage returns do not count */
    if (total != 0)
        return (int32_t)(total - added);
    if (error != 0) {
        if (error == 5) {
            *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
            *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 5;
        } else {
            CALL(Errno_MapOsError, error);
        }
        return -1;
    }
    /* a Ctrl-Z to a device is not an error */
    if (((*block)[index].flags & 0x40) && (*(uint8_t *)buf == 0x1a))
        return 0;
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x1c;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return -1;
}

/* CRT _getbuf: give a FILE a 4096-byte buffer, or fall back to its 2-byte internal one */
GAME_FN(0x5cd6e7, CDECLCALL, void, CRT_GetBuf, (uint32_t *fp)) {
    Crt_OpenStreamCount += 1;
    void *buf = (void *)CALL(Crt_Malloc, 0x1000);
    fp[2] = (uint32_t)buf;
    if (buf) {
        fp[3] |= 8;
        fp[6] = 0x1000;
    } else {
        fp[3] |= 4;
        fp[2] = (uint32_t)(fp + 5);
        fp[6] = 2;
    }
    fp[1] = 0;
    fp[0] = fp[2];
}

/* Looks up bit 0x40 in the 0x24-byte entry for a handle, 32 handles per block */
GAME_FN(0x5cd72b, CDECLCALL, uint32_t, CRT_FdIsDevice, (uint32_t handle)) {
    if (handle >= Lowio_HandleCount)
        return 0;

    uint32_t slot = (uint32_t)((int32_t)handle >> 5);
    uint32_t *table = &Lowio_Blocks;
    uint8_t *entry = (uint8_t *)(uintptr_t)table[slot];
    return (uint32_t)(entry[4 + (handle & 0x1f) * 0x24] & 0x40);
}

/* the table of stream pointers, read fresh on every use */
static uint32_t *Stream_Table(void) { return (uint32_t *)(uintptr_t)Stdio_Streams; }

/* the C runtime's _fcloseall: closes every file but stdin, stdout and stderr, returns how many */
GAME_FN(0x5cdd6e, CDECLCALL, int, CRT_FcloseAll, (void)) {
    int closed = 0;
    CALL(Crt_Lock, 2);
    for (int i = 3; i < Stdio_StreamCount; i++) {
        uint32_t file = Stream_Table()[i];
        if (file == 0) continue;
        if (FIELD(uint8_t, file, 0xc) & 0x83 && CALL(Crt_FClose, file) != 0xffffffff)
            closed++;
        if (i >= 20) {
            WIN32(DeleteCriticalSection, Stream_Table()[i] + 0x20);
            CALL(Crt_Free, Stream_Table()[i]);
            Stream_Table()[i] = 0;
        }
    }
    CALL(Crt_Unlock, 2);
    return closed;
}

/* CRT-style: find or allocate a free 0x24-byte ioinfo slot, lock it, return its index (or -1).
 * Each entry: 0 the OS handle, 4 flags with bit 0 in use, 8 users of the critical section at 0xc. */
GAME_FN(0x5cddef, CDECLCALL, int32_t, CRT_AllocIoSlot, (void)) {
    int32_t result = -1;
    int32_t idx = 0;                                   /* which slot of the block table */
    int32_t blockBase = 0;                             /* fd of the first entry in that block */
    uint32_t *slot = (uint32_t *)ADDR(Lowio_Blocks);   /* the block table entry being looked at */

    CALL(Crt_Lock, 0x12);
    for (;;) {
        uint32_t block = *slot;
        if (block == 0) {
            block = CALL(Crt_Malloc, 0x480);
            if (block != 0) {
                uint32_t entry = block;
                Lowio_HandleCount += 0x20;
                *slot = block;
                while (entry < *slot + 0x480) {
                    FIELD(uint8_t, entry, 4) = 0;
                    FIELD(uint32_t, entry, 0) = 0xffffffff;
                    FIELD(uint32_t, entry, 8) = 0;
                    FIELD(uint8_t, entry, 5) = 10;
                    entry += 0x24;
                }
                result = blockBase;
                CALL(CRT_LockIndexed, result);
            }
            break;
        }
        uint32_t entry = block;
        while (entry < *slot + 0x480) {
            if ((FIELD(uint8_t, entry, 4) & 1) == 0) {
                if (FIELD(uint32_t, entry, 8) == 0) {
                    CALL(Crt_Lock, 0x11);
                    if (FIELD(uint32_t, entry, 8) == 0) {
                        WIN32(InitializeCriticalSection, entry + 0xc);
                        FIELD(uint32_t, entry, 8) += 1;
                    }
                    CALL(Crt_Unlock, 0x11);
                }
                WIN32(EnterCriticalSection, entry + 0xc);
                if ((FIELD(uint8_t, entry, 4) & 1) == 0) {
                    FIELD(uint32_t, entry, 0) = 0xffffffff;
                    result = (int32_t)(entry - *slot) / 0x24 + blockBase;
                    break;
                }
                WIN32(LeaveCriticalSection, entry + 0xc);
            }
            entry += 0x24;
        }
        if (result != -1) break;
        blockBase += 0x20;
        slot++;
        idx++;
        if (idx == 0x40) break;
    }
    CALL(Crt_Unlock, 0x12);
    return result;
}

/* CRT _set_osfhnd: associate an OS handle with a CRT file descriptor */
GAME_FN(0x5cdf12, CDECLCALL, uint32_t, CRT_SetOsHandle, (uint32_t fd, uint32_t handle)) {
    if (fd < Lowio_HandleCount) {
        uint32_t *slot = &GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
        uint32_t off = (fd & 0x1f) * 0x24;
        if (FIELD(int32_t, *slot, off) == -1) {
            if (GAME_VAR(int32_t, ADDR(Crt_AppType)) == 1) {
                if (fd == 0) WIN32(SetStdHandle, 0xfffffff6, handle);       /* STD_INPUT_HANDLE */
                else if (fd == 1) WIN32(SetStdHandle, 0xfffffff5, handle);  /* STD_OUTPUT_HANDLE */
                else if (fd == 2) WIN32(SetStdHandle, 0xfffffff4, handle);  /* STD_ERROR_HANDLE */
            }
            FIELD(uint32_t, *slot, off) = handle;
            return 0;
        }
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return 0xffffffff;
}

/* CRT _free_osfhnd: clear the OS handle for a lowio fd, resetting std handle if needed */
GAME_FN(0x5cdf8e, CDECLCALL, int32_t, CRT_FreeOsfhnd, (uint32_t fh)) {
    if (fh < Lowio_HandleCount) {
        uint32_t *slot = &GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fh >> 5) * 4);
        uint32_t off = (fh & 0x1f) * 0x24;
        uint32_t block = *slot;
        if ((FIELD(uint8_t, block + off, 4) & 1) && FIELD(int32_t, block + off, 0) != -1) {
            if (GAME_VAR(int32_t, ADDR(Crt_AppType)) == 1) {
                uint32_t stdHandle;
                int isStd = 1;
                switch (fh) {
                case 0: stdHandle = 0xfffffff6; break;   /* STD_INPUT_HANDLE */
                case 1: stdHandle = 0xfffffff5; break;   /* STD_OUTPUT_HANDLE */
                case 2: stdHandle = 0xfffffff4; break;   /* STD_ERROR_HANDLE */
                default: isStd = 0;
                }
                if (isStd) WIN32(SetStdHandle, stdHandle, 0);
            }
            FIELD(uint32_t, *slot, off) = 0xffffffff;
            return 0;
        }
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return -1;
}

/* CRT _get_osfhandle: returns the OS handle for a file descriptor, or -1 with errno set to EBADF */
GAME_FN(0x5ce00d, CDECLCALL, uint32_t, CRT_GetOsHandle, (uint32_t fd)) {
    if (fd < Lowio_HandleCount) {
        uint32_t table = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
        uint8_t *entry = (uint8_t *)table + (fd & 0x1f) * 0x24;
        if (FIELD(uint8_t, entry, 4) & 1) {
            return FIELD(uint32_t, entry, 0);
        }
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return 0xffffffff;
}

/* CRT _lock_file: lazily initialise and enter the critical section for a stream or lock index */
GAME_FN(0x5ce04f, CDECLCALL, uint32_t, CRT_LockIndexed, (int32_t idx)) {
    uint32_t table = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + (idx >> 5) * 4);
    uint8_t *entry = (uint8_t *)table + (idx & 0x1f) * 0x24;
    if (FIELD(int32_t, entry, 8) == 0) {
        CALL(Crt_Lock, 0x11);
        if (FIELD(int32_t, entry, 8) == 0) {
            WIN32(InitializeCriticalSection, entry + 0xc);
            FIELD(int32_t, entry, 8) += 1;
        }
        CALL(Crt_Unlock, 0x11);
    }
    return WIN32(EnterCriticalSection, GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + (idx >> 5) * 4) + (idx & 0x1f) * 0x24 + 0xc);
}

/* CRT: leave the critical section of a file descriptor's ioinfo entry */
GAME_FN(0x5ce0ae, CDECLCALL, uint32_t, CRT_LeaveLock, (uint32_t idx)) {
    uint32_t table = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)idx >> 5) * 4);
    return WIN32(LeaveCriticalSection, table + (idx & 0x1f) * 0x24 + 0xc);
}

/* CRT _commit: flush the OS file handle behind a file descriptor, updating errno/doserrno on failure */
GAME_FN(0x5ce0d0, CDECLCALL, uint32_t, CRT_Commit, (uint32_t fd)) {
    uint32_t *chunk;
    uint32_t off;
    uint32_t error;

    if (fd >= Lowio_HandleCount) goto bad_fd;

    chunk = (uint32_t *)(ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
    off = (fd & 0x1f) * 0x24;
    if ((*(uint8_t *)(*chunk + off + 4) & 1) == 0) goto bad_fd;

    CALL(CRT_LockIndexed, fd);
    if ((*(uint8_t *)(*chunk + off + 4) & 1) == 0) goto locked_fail;

    {
        uint32_t handle = CALL(CRT_GetOsHandle, fd);
        if (WIN32(FlushFileBuffers, handle) == 0)
            error = WIN32(GetLastError);
        else
            error = 0;
        if (error != 0) {
            uint32_t *p = (uint32_t *)CALL(Crt_GetDosErrnoPtr);
            *p = error;
            goto locked_fail;
        }
        CALL(CRT_LeaveLock, fd);
        return error;
    }

locked_fail:
    {
        uint32_t *p = (uint32_t *)CALL(Crt_GetErrnoPtr);
        *p = 9;
    }
    error = 0xffffffff;
    CALL(CRT_LeaveLock, fd);
    return error;

bad_fd:
    {
        uint32_t *p = (uint32_t *)CALL(Crt_GetErrnoPtr);
        *p = 9;
    }
    return 0xffffffff;
}

/* CRT _sopen helper: opens a file with CreateFileA and registers the fd in the ioinfo table */
GAME_FN(0x5ce163, CDECLCALL, uint32_t, CRT_OpenFile, (const char *path, uint32_t oflag, uint32_t shflag, uint32_t pmode)) {
    struct { uint32_t size; uint32_t descriptor; uint32_t inheritable; } security;
    uint32_t desired_access, share_mode, disposition, attributes, fd, result, mode;
    uint8_t flags = 0;
    uint8_t special_flags;
    uint32_t handle, file_type;
    uint8_t *osfile;
    uint32_t pos;
    uint8_t ch;

    security.size = 0xc;
    security.descriptor = 0;
    if (oflag & 0x80) {  /* _O_NOINHERIT */
        security.inheritable = 0;
        flags = 0x10;
    } else {
        flags = 0;
        security.inheritable = 1;
    }
    /* text mode unless _O_BINARY is asked for, or the default file mode already says binary */
    if (!(oflag & 0x8000)) {
        if ((oflag & 0x4000) || Crt_DefaultFileMode != 0x8000)
            flags |= 0x80;
    }
    mode = oflag & 3;
    if (mode == 0) desired_access = 0x80000000;  /* GENERIC_READ */
    else if (mode == 1) desired_access = 0x40000000;  /* GENERIC_WRITE */
    else if (mode == 2) desired_access = 0xc0000000;  /* both */
    else goto bad;

    if (shflag == 0x10) share_mode = 0;
    else if (shflag == 0x20) share_mode = 1;  /* FILE_SHARE_READ */
    else if (shflag == 0x30) share_mode = 2;  /* FILE_SHARE_WRITE */
    else if (shflag == 0x40) share_mode = 3;  /* read and write */
    else goto bad;

    mode = oflag & 0x700;
    if ((int32_t)mode > 0x400) {
        if (mode == 0x500) disposition = 1;  /* CREATE_NEW */
        else if (mode == 0x600) disposition = 5;  /* TRUNCATE_EXISTING */
        else if (mode == 0x700) disposition = 1;
        else goto bad;
    } else {
        if (mode == 0x400 || mode == 0) disposition = 3;  /* OPEN_EXISTING */
        else if (mode == 0x100) disposition = 4;  /* OPEN_ALWAYS */
        else if (mode == 0x200) disposition = 5;
        else if (mode == 0x300) disposition = 2;  /* CREATE_ALWAYS */
        else goto bad;
    }

    attributes = 0x80;  /* FILE_ATTRIBUTE_NORMAL */
    if (oflag & 0x100) {  /* _O_CREAT */
        /* the write bit masked off by the umask: create the file read-only */
        if (((~Crt_Umask) & pmode & 0x80) == 0)
            attributes = 1;
    }
    if (oflag & 0x40) {  /* _O_TEMPORARY */
        attributes |= 0x4000000;
        desired_access |= 0x10000;
    }
    if (oflag & 0x1000)  /* _O_SHORT_LIVED */
        attributes |= 0x100;
    if (oflag & 0x20)  /* _O_SEQUENTIAL */
        attributes |= 0x8000000;
    else if (oflag & 0x10)  /* _O_RANDOM */
        attributes |= 0x10000000;

    fd = CALL(CRT_AllocIoSlot);
    if (fd == 0xffffffff) {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x18;  /* EMFILE */
        *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
        return 0xffffffff;
    }

    handle = WIN32(CreateFileA, path, desired_access, share_mode, &security, disposition, attributes, 0);
    if (handle == 0xffffffff) {
        uint32_t os_error = WIN32(GetLastError);
        CALL(Errno_MapOsError, os_error);
        result = 0xffffffff;
        goto done;
    }
    file_type = WIN32(GetFileType, handle);
    if (file_type == 0) {
        uint32_t os_error;
        WIN32(CloseHandle, handle);
        os_error = WIN32(GetLastError);
        CALL(Errno_MapOsError, os_error);
        result = 0xffffffff;
        goto done;
    }
    if (file_type == 2) flags |= 0x40;  /* character device */
    else if (file_type == 3) flags |= 8;  /* pipe */

    CALL(CRT_SetOsHandle, fd, handle);
    flags |= 1;  /* open */
    special_flags = flags & 0x48;  /* device or pipe, remembered before the open bit is stored */
    osfile = (uint8_t *)(GAME_VAR(uint32_t *, ADDR(Lowio_Blocks))[(int32_t)fd >> 5] + (fd & 0x1f) * 0x24 + 4);
    /* the ioinfo table is an array of pointers to blocks of 32 entries; this second value is the one used */
    osfile = (uint8_t *)(((uint32_t *)&Lowio_Blocks)[(int32_t)fd >> 5] + (fd & 0x1f) * 0x24 + 4);
    *osfile = flags;

    if (special_flags == 0 && (flags & 0x80) && (oflag & 2)) {  /* _O_RDWR in text mode */
        pos = CALL(Crt_SeekFileUnlocked, fd, 0xffffffff, 2);
        if (pos == 0xffffffff) {
            /* the seek may fail on a character device; only that error is forgiven */
            if (*(uint32_t *)CALL(Crt_GetDosErrnoPtr) != 0x83) {
                CALL(CRT_Close, fd);
                result = 0xffffffff;
                goto done;
            }
        } else {
            uint32_t bytes_read;
            ch = 0;
            bytes_read = CALL(CRT_Read, fd, &ch, 1);
            if (bytes_read == 0 && ch == 0x1a) {
                /* a text file ending in ^Z: cut the file there */
                if (CALL(File_SetLength, fd, pos) == 0xffffffff) {
                    CALL(CRT_Close, fd);
                    result = 0xffffffff;
                    goto done;
                }
            }
            if (CALL(Crt_SeekFileUnlocked, fd, 0, 0) == 0xffffffff) {
                CALL(CRT_Close, fd);
                result = 0xffffffff;
                goto done;
            }
        }
    }
    if (special_flags == 0 && (oflag & 8)) {  /* _O_APPEND */
        uint32_t base = ((uint32_t *)&Lowio_Blocks)[(int32_t)fd >> 5];
        *(uint8_t *)(base + (fd & 0x1f) * 0x24 + 4) |= 0x20;
    }
    result = fd;
done:
    CALL(CRT_LeaveLock, fd);
    return result;

bad:
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x16;  /* EINVAL */
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return 0xffffffff;
}

/* resizes an open file (fd) to `length` bytes, restoring the file position; returns 0 or -1 */
GAME_FN(0x5cf45a, CDECLCALL, int32_t, File_SetLength, (uint32_t fd, int32_t length)) {
    uint8_t buf[0x1000];
    int32_t saved_pos = (int32_t)CALL(Crt_SeekFileUnlocked, fd, 0, 1); /* SEEK_CUR */
    if (saved_pos == -1) return -1;
    int32_t file_end = (int32_t)CALL(Crt_SeekFileUnlocked, fd, 0, 2); /* SEEK_END */
    if (file_end == 0xffffffffu) return -1;
    int32_t remaining = length - file_end;
    int32_t result = 0;

    if (remaining < 0) {
        CALL(Crt_SeekFileUnlocked, fd, length, 0); /* SEEK_SET */
        uint32_t handle = CALL(CRT_GetOsHandle, fd);
        result = WIN32(SetEndOfFile, handle) ? 0 : -1;
        if (result == -1) {
            *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0xd; /* EACCES */
            uint32_t last_error = WIN32(GetLastError);
            *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = last_error;
        }
    } else if (remaining > 0) {
        CALL(Crt_MemSet, buf, 0, 0x1000);
        uint32_t old_mode = CALL(File_SetModeFlag, fd, 0x8000);
        while (remaining > 0) {
            int32_t written = (int32_t)CALL(Crt_WriteFileUnlocked, fd, buf, remaining < 0x1000 ? remaining : 0x1000);
            if (written == -1) {
                if (*(uint32_t *)CALL(Crt_GetDosErrnoPtr) == 5)
                    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0xd; /* EACCES */
                result = -1;
                break;
            }
            remaining -= written;
        }
        CALL(File_SetModeFlag, fd, old_mode);
    }

    CALL(Crt_SeekFileUnlocked, fd, saved_pos, 0); /* SEEK_SET */
    return result;
}

/* clears or sets bit 7 of a per-index flag byte, returning 0x4000 if the bit was set before, 0x8000 if not */
GAME_FN(0x5cfd09, CDECLCALL, int32_t, File_SetModeFlag, (int32_t idx, int32_t mode)) {
    uint32_t *table = &Lowio_Blocks;
    uint8_t *flag = (uint8_t *)(table[idx >> 5] + 4 + (idx & 0x1f) * 0x24);
    uint8_t old = *flag;

    if (mode == 0x8000) {
        *flag = (uint8_t)(old & 0x7f);
    } else if (mode == 0x4000) {
        *flag = (uint8_t)(old | 0x80);
    } else {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x16;
        return -1;
    }
    return (int32_t)(((0u - (uint32_t)((old & 0x80) != 0)) & 0xffffc000u) + 0x8000u);
}
