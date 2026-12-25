#include "../decomp.h"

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
        if ((oflag & 0x4000) || GAME_VAR(uint32_t, 0xa53ca8) != 0x8000)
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
        if (((~GAME_VAR(uint32_t, 0xa53990)) & pmode & 0x80) == 0)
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
