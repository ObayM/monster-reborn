/* Stream table, locking, flushing */
#include "../types/crt_file.h"

/* the C runtime's __initstdio: the table of FILE pointers, with the 20 built in ones */
GAME_FN(0x5caddf, CDECLCALL, void, Stdio_Init, (void)) {
#define NSTREAM GAME_VAR(int, ADDR(Stdio_StreamCount))
#define FILES GAME_VAR(uint32_t *, ADDR(Stdio_Streams))
    if (NSTREAM == 0) NSTREAM = 512;
    else if (NSTREAM < 20) NSTREAM = 20;

    if ((FILES = (uint32_t *)CALL(Crt_Calloc, NSTREAM, 4)) == NULL) {
        NSTREAM = 20;
        if ((FILES = (uint32_t *)CALL(Crt_Calloc, 20, 4)) == NULL) CALL(Crt_FatalExit, 0x1a);
    }
    for (int i = 0; i < 20; i++) FILES[i] = ADDR(Stdio_Files) + i * 0x20;

    /* the three standard streams must not keep a handle when the lowio block never got one */
    for (int i = 0; i < 3; i++) {
        uint8_t *blocks = (uint8_t *)Lowio_Blocks;
        int handle = FIELD(int, blocks, i * 0x24);
        if (handle == -1 || handle == 0) GAME_VAR(int, 0x5f1c28 + i * 0x20) = -1;
    }
}

/* the C runtime's __endstdio */
GAME_FN(0x5cae87, CDECLCALL, uint32_t, Stdio_End, (void)) {
    uint32_t flushed = CALL(Crt_FlushAll);
    if (!Crt_ExitFlag) return flushed;
    guest_shift(4);   /* a jmp */
    return CALL(CRT_FcloseAll);
}

/* locks a FILE: the 20 built in streams go through the lock table, anything else has its own critical section at +0x20 */
GAME_FN(0x5cae9b, CDECLCALL, void, CRT_LockFile, (uint32_t file)) {
    if (file >= ADDR(Stdio_Files) && file <= 0x5f1e78) {
        CALL(Crt_Lock, ((int32_t)(file - ADDR(Stdio_Files)) >> 5) + 0x1c);
        return;
    }
    WIN32(EnterCriticalSection, file + 0x20);
}

/* locks entry by index; low indices use the static lock table, others enter the critical section in the given block */
GAME_FN(0x5caeca, CDECLCALL, uint32_t, Crt_LockEntry, (int32_t index, uint32_t block)) {
    if (index < 0x14) {
        CALL(Crt_Lock, index + 0x1c);
        return 0;
    }
    return WIN32(EnterCriticalSection, block + 0x20);
}

/* unlocks a FILE: the counterpart of CRT_LockFile */
GAME_FN(0x5caeed, CDECLCALL, void, CRT_UnlockFile, (uint32_t file)) {
    if (file >= ADDR(Stdio_Files) && file <= 0x5f1e78) {
        CALL(Crt_Unlock, ((int32_t)(file - ADDR(Stdio_Files)) >> 5) + 0x1c);
        return;
    }
    WIN32(LeaveCriticalSection, file + 0x20);
}

/* CRT lock release: unlocks the static lock slot for ids below 0x14, else leaves the critical section in the given block */
GAME_FN(0x5caf1c, CDECLCALL, uint32_t, Crt_UnlockEntry, (int32_t id, uint32_t block)) {
    if (id < 0x14) return CALL(Crt_Unlock, id + 0x1c);
    return WIN32(LeaveCriticalSection, block + 0x20);
}

/* CRT _close(fd): validates the handle, locks it, closes it, unlocks it */
GAME_FN(0x5caf3f, CDECLCALL, uint32_t, CRT_Close, (uint32_t fd)) {
    if (fd < Lowio_HandleCount) {
        CrtHandle *handle = &((CrtHandle **)(uintptr_t)&Lowio_Blocks)[(int32_t)fd >> 5][fd & 0x1f];
        if (handle->flags & 1) {
            uint32_t result;
            CALL(CRT_LockIndexed, fd);
            result = CALL(Crt_CloseFd, fd);
            CALL(CRT_LeaveLock, fd);
            return result;
        }
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return 0xffffffff;
}

/* CRT _close on the OS level: closes the handle, frees the descriptor, returns 0 or -1 on error */
GAME_FN(0x5caf9c, CDECLCALL, int32_t, Crt_CloseFd, (uint32_t fd)) {
    uint32_t error = 0;
    if (CALL(CRT_GetOsHandle, fd) != 0xffffffff) {
        if (fd == 1 || fd == 2) {
            uint32_t stderr_handle = CALL(CRT_GetOsHandle, 2);
            if (CALL(CRT_GetOsHandle, 1) == stderr_handle) goto release;    /* stdout and stderr share one OS handle */
        }
        uint32_t os_handle = CALL(CRT_GetOsHandle, fd);
        if (!WIN32(CloseHandle, os_handle)) error = WIN32(GetLastError);
    }
release:
    CALL(CRT_FreeOsfhnd, fd);
    CrtHandle *handle = &((CrtHandle **)(uintptr_t)&Lowio_Blocks)[(int32_t)fd >> 5][fd & 0x1f];
    handle->flags = 0;
    if (error == 0) return 0;
    CALL(Errno_MapOsError, error);
    return -1;
}

/* the C library: frees a file's buffer */
GAME_FN(0x5cb01f, CDECLCALL, void, Crt_FreeBuffer, (CrtFile *file)) {
    if ((file->flags & 0x83) == 0 || (file->flags & 8) == 0) return;
    CALL(Crt_Free, file->base);
    *(uint16_t *)&file->flags &= 0xfbf7;
    file->next = 0;
    file->base = 0;
    file->count = 0;
}

/* flushes a stream, then commits it to disk if the stream was opened with the commit flag */
GAME_FN(0x5cb04a, CDECLCALL, int32_t, Crt_FlushCommit, (CrtFile *file)) {
    if (CALL(Crt_Flush, file) != 0) return -1;
    if (file->flags & 0x4000) return CALL(CRT_Commit, file->fd) != 0 ? -1 : 0;
    return 0;
}

/* CRT _flush: writes out what a stream has buffered and resets the buffer */
GAME_FN(0x5cb078, CDECLCALL, int32_t, Crt_Flush, (CrtFile *file)) {
    int32_t result = 0;
    if ((file->flags & 3) == 2 && (file->flags & 0x108)) {
        int32_t pending = (int32_t)(file->next - file->base);
        if (pending > 0) {
            int32_t written = (int32_t)CALL(Crt_WriteFile, file->fd, file->base, pending);
            if (written == pending) {
                if (file->flags & 0x80) file->flags &= 0xfffffffd;
            } else {
                file->flags |= 0x20;
                result = -1;
            }
        }
    }
    file->count = 0;
    file->next = file->base;
    return result;
}

/* the C runtime's _flushall */
GAME_FN(0x5cb0d4, CDECLCALL, uint32_t, Crt_FlushAll, (void)) { return CALL(Crt_FlushAllStreams, 1); }

/* CRT-style loop over all open streams: flush/commit; mode 1 returns count of flushed, mode 0 returns -1 on error */
GAME_FN(0x5cb0dd, CDECLCALL, int32_t, Crt_FlushAllStreams, (int32_t mode)) {
    int32_t count = 0;
    int32_t err = 0;
    CALL(Crt_Lock, 2);
    for (int32_t i = 0; i < Stdio_StreamCount; i++) {
        CrtFile *file = (CrtFile *)GAME_VAR(uint32_t *, ADDR(Stdio_Streams))[i];
        if (file == NULL || (file->flags & 0x83) == 0)
            continue;
        CALL(Crt_LockEntry, i, file);
        file = (CrtFile *)GAME_VAR(uint32_t *, ADDR(Stdio_Streams))[i];
        uint32_t flags = file->flags;
        if ((flags & 0x83) != 0) {
            if (mode == 1) {
                if ((int32_t)CALL(Crt_FlushCommit, file) != -1)
                    count++;
            } else if (mode == 0 && (flags & CRT_FILE_WRITE) != 0) {
                if ((int32_t)CALL(Crt_FlushCommit, file) == -1)
                    err = -1;
            }
        }
        CALL(Crt_UnlockEntry, i, GAME_VAR(uint32_t *, ADDR(Stdio_Streams))[i]);
    }
    CALL(Crt_Unlock, 2);
    if (mode == 1)
        return count;
    return err;
}

/* CRT _GetStringTypeA wrapper: picks the A or W API once, then converts and calls GetStringTypeW if needed */
GAME_FN(0x5cb181, CDECLCALL, uint32_t, Crt_GetStringTypeA, (uint32_t dwInfoType, const char *str, int32_t len, uint16_t *charType, uint32_t codePage, uint32_t lcid, int32_t wide)) {
    uint16_t probe[2];
    uint32_t mode = Crt_CachedCodePage;
    if (mode == 0) {
        if (WIN32(GetStringTypeW, 1, ADDR(Crt_CharTypes), 1, probe)) {
            mode = 1;
        } else if (!WIN32(GetStringTypeA, 0, 1, ADDR(DeckTable_SearchText), 1, probe)) {
            return 0;
        } else {
            mode = 2;
        }
        Crt_CachedCodePage = mode;
    }
    if (mode == 2) {
        if (lcid == 0)
            lcid = Locale_CtypeId;
        return WIN32(GetStringTypeA, lcid, dwInfoType, str, len, charType);
    }
    if (mode != 1)
        return 0;
    if (codePage == 0)
        codePage = Locale_CodePage;
    uint32_t flags = (wide != 0 ? 8u : 0u) + 1;
    uint32_t wide_count = WIN32(MultiByteToWideChar, codePage, flags, str, len, 0, 0);
    if (wide_count == 0)
        return 0;
    uint16_t *wide_text = __builtin_alloca((wide_count * 2 + 3) & ~3u);
    CALL(Crt_MemSet, wide_text, 0, wide_count * 2);
    uint32_t count = WIN32(MultiByteToWideChar, codePage, 1, str, len, wide_text, wide_count);
    if (count == 0)
        return 0;
    return WIN32(GetStringTypeW, dwInfoType, wide_text, count, charType);
}

/* the two FILE objects this serves, and their shared 4KB buffers next to Crt_OpenStreamCount */
#define STREAM_FILE0 ((CrtFile *)0x5f1c38)
#define STREAM_FILE1 ((CrtFile *)0x5f1c58)
#define STREAM_BUFFERS GAME_VAR(uint32_t, 0x0a53b58)

/* the CRT reads and sets the low half of CrtFile.flags as one 16-bit word */
#define STREAM_FLAGS(file) (*(uint16_t *)&(file)->flags)

/* initializes one of two 4KB buffered streams backed by shared global buffers */
GAME_FN(0x5cb2ca, CDECLCALL, uint32_t, Stream_Init, (CrtFile *file)) {
    if (CALL(CRT_FdIsDevice, file->fd) == 0)
        return 0;
    if (file != STREAM_FILE0 && file != STREAM_FILE1)
        return 0;
    uint32_t which = (file == STREAM_FILE0) ? 0 : 1;

    Crt_OpenStreamCount++;
    if ((STREAM_FLAGS(file) & 0x10c) != 0)
        return 0;

    uint32_t *slot = &STREAM_BUFFERS + which;
    uint32_t buffer = *slot;
    if (buffer == 0) {
        buffer = CALL(Crt_Malloc, 0x1000);
        *slot = buffer;
        if (buffer == 0) {
            /* no memory: fall back to the one-character buffer inside the FILE itself */
            uint8_t *inline_buffer = (uint8_t *)&file->char_buffer;
            file->base = inline_buffer;
            file->next = inline_buffer;
            file->buffer_size = 2;
            file->count = 2;
            STREAM_FLAGS(file) |= 0x1102;
            return 1;
        }
    }
    uint8_t *mem = (uint8_t *)buffer;
    file->buffer_size = 0x1000;
    file->base = mem;
    file->next = mem;
    file->count = 0x1000;
    STREAM_FLAGS(file) |= 0x1102;
    return 1;
}

/* flush and clear a CRT file's buffer state when it is marked active */
GAME_FN(0x5cb357, CDECLCALL, void, CrtFile_Reset, (uint32_t in_use, CrtFile *file)) {
    if (in_use != 0 && (FIELD(uint8_t, file, 0x0d) & 0x10) != 0) {
        CALL(Crt_Flush, file);
        FIELD(uint8_t, file, 0x0d) &= 0xee;
        file->buffer_size = 0;
        file->next = NULL;
        file->base = NULL;
    }
}

/* CRT _lseek wrapper: validates the descriptor, locks it, calls the worker, unlocks */
GAME_FN(0x5cb381, CDECLCALL, uint32_t, Crt_SeekFile, (uint32_t fd, uint32_t offset, uint32_t origin)) {
    if (fd < Lowio_HandleCount &&
        (FIELD(uint8_t, (&Lowio_Blocks)[(int32_t)fd >> 5] + (fd & 0x1f) * 0x24, 4) & 1) != 0) {
        uint32_t result;
        CALL(CRT_LockIndexed, fd);
        result = CALL(Crt_SeekFileUnlocked, fd, offset, origin);
        CALL(CRT_LeaveLock, fd);
        return result;
    }
    FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;   /* EBADF */
    FIELD(uint32_t, CALL(Crt_GetDosErrnoPtr), 0) = 0;
    return 0xffffffff;
}
