#include "../decomp.h"

/* CRT _sopen helper: opens a file with CreateFileA and registers the fd in the ioinfo table */
GAME_FN(0x5ce163, CDECLCALL, uint32_t, CRT_OpenFile, (const char *path, uint32_t oflag, uint32_t shflag, uint32_t pmode)) {
    struct { uint32_t nLength; uint32_t lpSD; uint32_t bInherit; } sa;
    uint32_t access, share, disp, attrs, fd, result, m;
    uint8_t flags = 0;
    uint8_t tmp;
    uint32_t handle, ftype;
    uint8_t *entry;
    uint32_t pos;
    uint8_t ch;

    sa.nLength = 0xc;
    sa.lpSD = 0;
    if (oflag & 0x80) {
        sa.bInherit = 0;
        flags = 0x10;
    } else {
        flags = 0;
        sa.bInherit = 1;
    }
    if (!(oflag & 0x8000)) {
        if ((oflag & 0x4000) || GAME_VAR(uint32_t, 0xa53ca8) != 0x8000)
            flags |= 0x80;
    }
    m = oflag & 3;
    if (m == 0) access = 0x80000000;
    else if (m == 1) access = 0x40000000;
    else if (m == 2) access = 0xc0000000;
    else goto bad;

    if (shflag == 0x10) share = 0;
    else if (shflag == 0x20) share = 1;
    else if (shflag == 0x30) share = 2;
    else if (shflag == 0x40) share = 3;
    else goto bad;

    m = oflag & 0x700;
    if ((int32_t)m > 0x400) {
        if (m == 0x500) disp = 1;
        else if (m == 0x600) disp = 5;
        else if (m == 0x700) disp = 1;
        else goto bad;
    } else {
        if (m == 0x400 || m == 0) disp = 3;
        else if (m == 0x100) disp = 4;
        else if (m == 0x200) disp = 5;
        else if (m == 0x300) disp = 2;
        else goto bad;
    }

    attrs = 0x80;
    if (oflag & 0x100) {
        if (((~GAME_VAR(uint32_t, 0xa53990)) & pmode & 0x80) == 0)
            attrs = 1;
    }
    if (oflag & 0x40) {
        attrs |= 0x4000000;
        access |= 0x10000;
    }
    if (oflag & 0x1000)
        attrs |= 0x100;
    if (oflag & 0x20)
        attrs |= 0x8000000;
    else if (oflag & 0x10)
        attrs |= 0x10000000;

    fd = CALL(CRT_AllocIoSlot);
    if (fd == 0xffffffff) {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x18;
        *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
        return 0xffffffff;
    }

    handle = WIN32(CreateFileA, path, access, share, &sa, disp, attrs, 0);
    if (handle == 0xffffffff) {
        uint32_t err = WIN32(GetLastError);
        CALL(Errno_MapOsError, err);
        result = 0xffffffff;
        goto done;
    }
    ftype = WIN32(GetFileType, handle);
    if (ftype == 0) {
        uint32_t err;
        WIN32(CloseHandle, handle);
        err = WIN32(GetLastError);
        CALL(Errno_MapOsError, err);
        result = 0xffffffff;
        goto done;
    }
    if (ftype == 2) flags |= 0x40;
    else if (ftype == 3) flags |= 8;

    CALL(CRT_SetOsHandle, fd, handle);
    flags |= 1;
    tmp = flags & 0x48;
    entry = (uint8_t *)(GAME_VAR(uint32_t *, ADDR(Lowio_Blocks))[(int32_t)fd >> 5] + (fd & 0x1f) * 0x24 + 4);
    /* table is an array of pointers indexed by fd>>5 */
    entry = (uint8_t *)(((uint32_t *)0xa585c0)[(int32_t)fd >> 5] + (fd & 0x1f) * 0x24 + 4);
    *entry = flags;

    if (tmp == 0 && (flags & 0x80) && (oflag & 2)) {
        pos = CALL(Crt_SeekFileUnlocked, fd, 0xffffffff, 2);
        if (pos == 0xffffffff) {
            if (*(uint32_t *)CALL(Crt_GetDosErrnoPtr) != 0x83) {
                CALL(CRT_Close, fd);
                result = 0xffffffff;
                goto done;
            }
        } else {
            uint32_t r;
            ch = 0;
            r = CALL(CRT_Read, fd, &ch, 1);
            if (r == 0 && ch == 0x1a) {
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
    if (tmp == 0 && (oflag & 8)) {
        uint32_t base = ((uint32_t *)0xa585c0)[(int32_t)fd >> 5];
        *(uint8_t *)(base + (fd & 0x1f) * 0x24 + 4) |= 0x20;
    }
    result = fd;
done:
    CALL(CRT_LeaveLock, fd);
    return result;

bad:
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x16;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return 0xffffffff;
}
