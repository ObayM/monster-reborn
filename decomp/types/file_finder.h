/* Lists the files matching a pattern, in folders and inside .dat archives (vtable FileFinder_Vtable) */
#pragma once
#include "std.h"

typedef struct FileFinder FileFinder;
struct FileFinder {
    uint32_t vtbl;              /* 0x00 */
    String pattern;             /* 0x04  "*.*" until set */
    String folder;              /* 0x14 */
    uint32_t find;              /* 0x24  FindFirstFile handle, -1 closed */
    uint8_t recurse;            /* 0x28 */
    uint8_t unknown_29;         /* 0x29 */
    FileFinder *child;          /* 0x2c  going through a folder */
    uint8_t unknown_30;         /* 0x30 */
    uint32_t archive;           /* 0x34  file handle, -1 closed */
    uint32_t entries_left;      /* 0x38 */
    uint32_t archive_mode;      /* 0x3c */
    String archive_path;        /* 0x40 */
};
_Static_assert(sizeof(FileFinder) == 0x50, "FileFinder");
_Static_assert(offsetof(FileFinder, find) == 0x24, "FileFinder.find");
_Static_assert(offsetof(FileFinder, archive_path) == 0x40, "FileFinder.archive_path");
