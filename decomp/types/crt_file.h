/* the C library's FILE and its table of open file descriptors (Visual C++ 6) */
#pragma once
#include "std.h"

typedef struct CrtFile {
    uint8_t *next;              /* 0x00  where the next byte is read or written */
    int32_t count;              /* 0x04  bytes left in the buffer */
    uint8_t *base;              /* 0x08 */
    uint32_t flags;             /* 0x0c  CRT_FILE_ */
    int32_t fd;                 /* 0x10 */
    uint32_t char_buffer;       /* 0x14  used when no buffer could be made */
    int32_t buffer_size;        /* 0x18 */
    char *temp_name;            /* 0x1c */
} CrtFile;
_Static_assert(sizeof(CrtFile) == 0x20, "CrtFile");
_Static_assert(offsetof(CrtFile, fd) == 0x10, "CrtFile.fd");

enum { CRT_FILE_READ = 0x01, CRT_FILE_WRITE = 0x02, CRT_FILE_STRING = 0x40 };

/* one descriptor, Lowio_Blocks points at blocks of 32 */
typedef struct CrtHandle {
    uint32_t os_handle;         /* 0x00  -1 when there is none */
    uint8_t flags;              /* 0x04  1 is open, 0x40 is a device */
    uint8_t pipe_char;          /* 0x05 */
    uint32_t lock_ready;        /* 0x08 */
    uint8_t lock[0x18];         /* 0x0c  CRITICAL_SECTION */
} CrtHandle;
_Static_assert(sizeof(CrtHandle) == 0x24, "CrtHandle");
_Static_assert(offsetof(CrtHandle, lock) == 0x0c, "CrtHandle.lock");
