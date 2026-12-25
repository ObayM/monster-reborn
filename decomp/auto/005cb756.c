#include "../types/crt_file.h"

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
