#include "../types/crt_file.h"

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
