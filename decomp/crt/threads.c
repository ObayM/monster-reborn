/* Threads and per-thread data */
#include "../decomp.h"

/* thread start in the style of _beginthreadex: allocates the per-thread block, creates the thread suspended, then resumes it */
GAME_FN(0x5c5c72, CDECLCALL, uint32_t, Thread_Begin, (uint32_t startRoutine, uint32_t stackSize, uint32_t arg)) {
    uint32_t err = 0;
    uint8_t *ptd = (uint8_t *)CALL(Crt_Calloc, 1, 0x74);
    if (ptd) {
        CALL(Crt_InitPtd, ptd);
        FIELD(uint32_t, ptd, 0x48) = startRoutine;
        FIELD(uint32_t, ptd, 0x4c) = arg;
        uint32_t thread = WIN32(CreateThread, 0, stackSize, AT_Thread_StartRoutine, ptd, 4, ptd);
        FIELD(uint32_t, ptd, 0x4) = thread;
        if (thread != 0 && WIN32(ResumeThread, thread) != 0xffffffff) return thread;
        err = WIN32(GetLastError);
    }
    CALL(Crt_Free, ptd);
    if (err != 0) CALL(Errno_MapOsError, err);
    return 0xffffffff;
}

/* CRT thread start routine: stores the thread data in TLS, runs the user thread function, then exits the thread */
GAME_FN(0x5c5ce9, STDCALL, uint32_t, Thread_StartRoutine, (void *ptd)) {
    if (!WIN32(TlsSetValue, Thread_TlsSlot, ptd)) {
        CALL(Crt_FatalExit, 0x10);
    }
    if (Crt_ThreadStartHook != 0) {
        CALL_CDECL(Crt_ThreadStartHook);
    }
    CALL_CDECL(FIELD(uint32_t, ptd, 0x48), FIELD(uint32_t, ptd, 0x4c));
    CALL(CRT_EndThread);
    return 0;
}

/* the C library's thread exit: runs the optional hook, frees per-thread data, closes the thread handle, exits */
GAME_FN(0x5c5d7c, CDECLCALL, uint32_t, CRT_EndThread, (void)) {
    uint32_t hook = Crt_ThreadEndHook;
    if (hook) {
        CALL_CDECL(hook);
    }
    uint32_t ptd = CALL(Crt_GetPtd);
    if (ptd == 0) {
        CALL(Crt_FatalExit, 0x10);
    }
    uint32_t handle = FIELD(uint32_t, ptd, 4);
    if (handle != 0xffffffff) {
        WIN32(CloseHandle, handle);
    }
    CALL(Crt_FreePtd, ptd);
    return WIN32(ExitThread, 0);
}

/* initializes four global critical sections (pointers stored in globals) */
GAME_FN(0x5c6445, CDECLCALL, uint32_t, Crt_InitCriticalSections, (void)) {
    uint32_t init = IMPORT(InitializeCriticalSection);
    CALL_STD(init, Crt_LockSection0);
    CALL_STD(init, Crt_LockSection1);
    CALL_STD(init, Crt_LockSection2);
    return CALL_STD(init, GAME_VAR(uint32_t, 0x5f0ef4));
}

/* CRT _lock(n): lazily allocate and enter the critical section for lock number n */
GAME_FN(0x5c646e, CDECLCALL, uint32_t, Crt_Lock, (int32_t n)) {
    uint32_t *slot = &Crt_Locks[n];
    if (*slot == 0) {
        uint32_t cs = CALL(Crt_Malloc, 0x18);
        if (cs == 0) {
            CALL(Crt_FatalExit, 0x11);
        }
        CALL(Crt_Lock, 0x11);
        if (*slot == 0) {
            WIN32(InitializeCriticalSection, cs);
            *slot = cs;
        } else {
            CALL(Crt_Free, cs);
        }
        CALL(Crt_Unlock, 0x11);
    }
    return WIN32(EnterCriticalSection, *slot);
}

/* leaves the critical section at index in the array at Crt_Locks */
GAME_FN(0x5c64cf, CDECLCALL, uint32_t, Crt_Unlock, (int32_t index)) {
    return WIN32(LeaveCriticalSection, Crt_Locks[index]);
}

/* CRT per-thread data init: allocates the TLS slot and the main thread's data block */
GAME_FN(0x5c6d4c, CDECLCALL, uint32_t, Crt_InitThreadData, (void)) {
    CALL(Crt_InitCriticalSections);
    Thread_TlsSlot = WIN32(TlsAlloc);
    if (Thread_TlsSlot == 0xffffffff) return 0;
    uint32_t ptd = CALL(Crt_Calloc, 1, 0x74);
    if (ptd == 0) return 0;
    if (WIN32(TlsSetValue, Thread_TlsSlot, ptd) == 0) return 0;
    CALL(Crt_InitPtd, ptd);
    uint32_t tid = WIN32(GetCurrentThreadId);
    FIELD(uint32_t, ptd, 4) |= 0xffffffff;
    FIELD(uint32_t, ptd, 0) = tid;
    return 1;
}

/* sets up a fresh per-thread data block: the shared atexit callback and a state flag */
GAME_FN(0x5c6da0, CDECLCALL, void, Crt_InitPtd, (uint32_t ptd)) {
    FIELD(uint32_t, ptd, 0x50) = ADDR(Crt_DefaultXcptCode);
    FIELD(uint32_t, ptd, 0x14) = 1;
}

/* CRT _getptd: the per-thread data block, allocated on first use */
GAME_FN(0x5c6db3, CDECLCALL, uint32_t *, Crt_GetPtd, (void)) {
    uint32_t err = WIN32(GetLastError);
    uint32_t *ptd = (uint32_t *)WIN32(TlsGetValue, Thread_TlsSlot);
    if (ptd == NULL) {
        ptd = (uint32_t *)CALL(Crt_Calloc, 1, 0x74);
        if (ptd != NULL && WIN32(TlsSetValue, Thread_TlsSlot, ptd) != 0) {
            CALL(Crt_InitPtd, ptd);
            uint32_t tid = WIN32(GetCurrentThreadId);
            ptd[1] = 0xffffffff;
            ptd[0] = tid;
        } else {
            CALL(Crt_FatalExit, 0x10);
        }
    }
    WIN32(SetLastError, err);
    return ptd;
}

/* the fields of the per-thread block that hold their own allocation; the game only frees them,
 * so what each one means stays unknown */
struct CrtThreadData {
    uint8_t unused[0x24];
    uint32_t block0x24;
    uint32_t block0x28;
    uint32_t unused2[1];    /* 0x2c */
    uint32_t block0x30;
    uint32_t unused3[1];    /* 0x34 */
    uint32_t block0x38;
    uint32_t unused4[1];    /* 0x3c */
    uint32_t block0x40;
    uint32_t block0x44;
    uint32_t unused5[2];    /* 0x48 */
    uint32_t block0x50;
};

/* frees the per-thread CRT data block of the given or current thread, then clears the TLS slot */
GAME_FN(0x5c6e1a, CDECLCALL, void, Crt_FreePtd, (void *ptd)) {
    if (Thread_TlsSlot == 0xffffffff) return;
    if (ptd == NULL) ptd = (void *)WIN32(TlsGetValue, Thread_TlsSlot);
    if (ptd != NULL) {
        struct CrtThreadData *data = ptd;
        if (data->block0x24 != 0) CALL(Crt_Free, data->block0x24);
        if (data->block0x28 != 0) CALL(Crt_Free, data->block0x28);
        if (data->block0x30 != 0) CALL(Crt_Free, data->block0x30);
        if (data->block0x38 != 0) CALL(Crt_Free, data->block0x38);
        if (data->block0x40 != 0) CALL(Crt_Free, data->block0x40);
        if (data->block0x44 != 0) CALL(Crt_Free, data->block0x44);
        /* the atexit table is a static, never freed */
        if (data->block0x50 != 0x5f1ec8) CALL(Crt_Free, data->block0x50);
        CALL(Crt_Free, ptd);
    }
    WIN32(TlsSetValue, Thread_TlsSlot, 0);
}
