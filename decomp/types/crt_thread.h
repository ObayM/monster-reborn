/* what the C library keeps for every thread, made by Crt_GetPtd */
#pragma once
#include "std.h"

typedef struct CrtThread {
    uint32_t id;                /* 0x00 */
    uint32_t handle;            /* 0x04 */
    int32_t error;              /* 0x08  errno */
    uint32_t os_error;          /* 0x0c */
    uint32_t unknown_10;        /* 0x10 */
    uint32_t rand_seed;         /* 0x14 */
    uint8_t unknown_18[0x30];   /* 0x18 */
    uint32_t start;             /* 0x48  the thread's function */
    uint32_t start_arg;         /* 0x4c */
    uint32_t signal_actions;    /* 0x50 */
    uint8_t unknown_54[0x0c];   /* 0x54 */
    uint32_t terminate;         /* 0x60 */
    uint32_t unknown_64;        /* 0x64 */
    uint32_t translator;        /* 0x68  turns system exceptions into C++ ones */
    uint8_t unknown_6c[0x08];   /* 0x6c */
} CrtThread;
_Static_assert(sizeof(CrtThread) == 0x74, "CrtThread");
_Static_assert(offsetof(CrtThread, terminate) == 0x60, "CrtThread.terminate");
