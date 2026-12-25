/* Threads with an event to stop them */
#include "../decomp.h"

/* sets up a fresh thread object: vtable, no handle, no event, flags clear */
GAME_FN(0x564f60, THISCALL, void *, Thread_Init, (void *self)) {
    FIELD(uint32_t, self, 0x0) = ADDR(Thread_Vtable);
    FIELD(uint32_t, self, 0x8) = 0xffffffff;
    FIELD(uint8_t, self, 0x4) = 0;
    FIELD(uint8_t, self, 0x5) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    return self;
}

GAME_DELETE(0x564f80, Thread_Delete, Thread_Destroy)

GAME_FN(0x564fa0, THISCALL, uint32_t, Thread_Destroy, (uint32_t *self)) {
    *self = ADDR(Thread_Vtable);
    return CALL(Thread_Join, self);
}

/* starts the thread and returns 1 when it could not be created */
GAME_FN(0x564fb0, THISCALL, uint32_t, Thread_Start, (void *self)) {
    void **vtbl = *(void ***)self;
    CALL_THIS(vtbl[2], self);
    uint32_t handle = CALL(Thread_Begin, AT_Thread_Main, 0, self);
    FIELD(uint32_t, self, 8) = handle;
    return handle == 0xffffffff;
}

/* waits for the owned thread handle to finish (unless it is the current thread) and clears it */
GAME_FN(0x564fe0, THISCALL, uint32_t, Thread_Join, (void *self)) {
    CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0))[6], self);
    if (FIELD(uint32_t, self, 8) == 0xffffffff) {
        return 0;
    }
    uint32_t current_tid = WIN32(GetCurrentThreadId);
    if (FIELD(uint32_t, self, 8) == current_tid) {
        return 2;
    }
    uint32_t wait_result = WIN32(WaitForSingleObject, FIELD(uint32_t, self, 8), 0xffffffff);
    FIELD(uint32_t, self, 8) = 0xffffffff;
    return wait_result != 0;
}

/* Same as Thread_Main, but on the caller's thread. */
GAME_FN(0x565030, THISCALL, uint32_t, Thread_RunHere, (void *self)) {
    void **vtbl = *(void ***)self;
    CALL_THIS(vtbl[9], self);
    vtbl = *(void ***)self;
    CALL_THIS(vtbl[0], self);
    vtbl = *(void ***)self;
    CALL_THIS(vtbl[10], self);
    return 0;
}

GAME_FN(0x565050, CDECLCALL, uint32_t, Thread_Main, (void *obj)) {
    void **vtbl = *(void ***)obj;
    CALL_THIS(vtbl[9], obj);
    vtbl = *(void ***)obj;
    CALL_THIS(vtbl[0], obj);
    vtbl = *(void ***)obj;
    return CALL_THIS(vtbl[10], obj);
}

/* Clears the running flag and sets the event. */
GAME_FN(0x565070, THISCALL, uint32_t, Thread_AskToStop, (char *self)) {
    self[5] = 0;
    return WIN32(SetEvent, *(uint32_t *)(self + 0xc));
}

GAME_FN(0x565080, THISCALL, void, Thread_CreateEvent, (void *self)) {
    void **vtbl = *(void ***)self;
    CALL_THIS(vtbl[10], self);
    FIELD(uint32_t, self, 0xc) = WIN32(CreateEventA, 0, 0, 0, 0);
    FIELD(uint8_t, self, 4) = 1;
    FIELD(uint8_t, self, 5) = 1;
}

/* closes the handle stored at +0xc (if any) and clears the flag byte at +4 */
GAME_FN(0x5650b0, THISCALL, void, Thread_CloseEvent, (uint8_t *self)) {
    if (FIELD(uint32_t, self, 0xc) != 0) {
        WIN32(CloseHandle, FIELD(uint32_t, self, 0xc));
        FIELD(uint32_t, self, 0xc) = 0;
    }
    FIELD(uint8_t, self, 4) = 0;
}

/* 1 the event was set, 0 time is up, -1 there is none. */
GAME_FN(0x5650d0, THISCALL, uint32_t, Thread_WaitForStop, (uint32_t *self, uint32_t timeout)) {
    uint32_t handle = FIELD(uint32_t, self, 0xc);
    if (handle == 0) {
        return 0xffffffff;
    }
    uint32_t wait_result = WIN32(WaitForSingleObject, handle, timeout);
    return wait_result != 0x102;
}

GAME_EMPTY_INIT(0x565100, Thread_StaticInit)
