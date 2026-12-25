#include "../types/crt_file.h"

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
