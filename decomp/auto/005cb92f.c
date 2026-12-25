#include "../decomp.h"

/* CRT _openfile-style helper: parses fopen mode string, opens the file, and initializes the FILE stream */
GAME_FN(0x5cb92f, CDECLCALL, uint32_t *, Crt_OpenFile_5cb92f, (uint32_t path, const char *mode, uint32_t shflag, uint32_t *stream)) {
    uint32_t sflags = GAME_VAR(uint32_t, 0xa53c7c);
    uint32_t oflag;
    uint32_t cont;
    int32_t seqrand = 0;
    int32_t cn = 0;
    int32_t fd;
    char c = *mode;

    if (c == 'a') {
        oflag = 0x109;
        sflags |= 2;
    } else if (c == 'r') {
        oflag = 0;
        sflags |= 1;
    } else if (c == 'w') {
        oflag = 0x301;
        sflags |= 2;
    } else {
        return (uint32_t *)0;
    }
    cont = 1;

    for (;;) {
        c = mode[1];
        mode++;
        if (c == 0 || cont == 0)
            break;
        switch ((int32_t)c) {
        case 'T':
            if (oflag & 0x1000) goto fail;
            oflag |= 0x1000;
            break;
        case '+':
            if (oflag & 2) goto fail;
            oflag = (oflag & 0xfffffffe) | 2;
            sflags = (sflags & 0xfffffffc) | 0x80;
            break;
        case 'D':
            if (oflag & 0x40) goto fail;
            oflag |= 0x40;
            break;
        case 'R':
            if (seqrand) goto fail;
            seqrand = 1;
            oflag |= 0x10;
            break;
        case 'S':
            if (seqrand) goto fail;
            seqrand = 1;
            oflag |= 0x20;
            break;
        case 'b':
            if (oflag & 0xc000) goto fail;
            oflag |= 0x8000;
            break;
        case 'c':
            if (cn) goto fail;
            cn = 1;
            sflags |= 0x4000;
            break;
        case 'n':
            if (cn) goto fail;
            cn = 1;
            sflags &= 0xffffbfff;
            break;
        case 't':
            if (oflag & 0xc000) goto fail;
            oflag |= 0x4000;
            break;
        default:
        fail:
            cont = 0;
            break;
        }
    }

    fd = (int32_t)CALL(CRT_OpenFile_5ce163, path, oflag, shflag, 0x1a4);
    if (fd < 0)
        return (uint32_t *)0;
    GAME_VAR(uint32_t, 0xa53b50)++;
    stream[3] = sflags;
    stream[1] = 0;
    stream[0] = 0;
    stream[2] = 0;
    stream[7] = 0;
    stream[4] = (uint32_t)fd;
    return stream;
}
