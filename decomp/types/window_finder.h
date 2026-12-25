/* Finds the window of another copy of a program and brings it to the front */
#pragma once
#include "std.h"

typedef struct WindowFinder {
    String exe_name;            /* 0x00  without directory */
    uint32_t create_snapshot;   /* 0x10  CreateToolhelp32Snapshot */
    uint32_t process_first;     /* 0x14 */
    uint32_t process_next;      /* 0x18 */
} WindowFinder;
_Static_assert(sizeof(WindowFinder) == 0x1c, "WindowFinder");
_Static_assert(offsetof(WindowFinder, create_snapshot) == 0x10, "WindowFinder.create_snapshot");
