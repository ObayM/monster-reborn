/* Which program and screen each thread has */
#include "../types/win_app.h"

GAME_FN(0x494170, CDECLCALL, uint32_t, ThreadTable_StaticInitEntries, (void)) {
    CALL(ThreadTable_ConstructEntries);
    return CALL(ThreadTable_RegisterEntriesExit);
}

/* thunk: runs the thiscall Vector_Construct on the global thread table */
GAME_FN(0x494180, CDECLCALL, uint32_t, ThreadTable_ConstructEntries, (void)) {
    return CALL(Vector_Construct, &ThreadTable_Entries);
}

/* registers the table's destructor with the C library's atexit */
GAME_FN(0x494190, CDECLCALL, uint32_t, ThreadTable_RegisterEntriesExit, (void)) {
    return CALL(Exit_Register, AT_ThreadTable_DestructEntries);
}

/* on the way out, free the thread table once */
GAME_FN(0x4941a0, CDECLCALL, void, ThreadTable_DestructEntries, (void)) {
    if (!(ThreadTable_EntriesExitGuard & 1)) {
        ThreadTable_EntriesExitGuard |= 1;
        CALL(Vector_FreeEntries, &ThreadTable_Entries);
    }
}

/* sets up the lock table and registers its cleanup at exit */
GAME_FN(0x494210, CDECLCALL, uint32_t, ThreadTable_StaticInitLock, (void)) {
    CALL(ThreadTable_ConstructLock);
    return CALL(ThreadTable_RegisterLockExit);
}

/* forwards to the function at Lockable_Construct with a global object as its 'this' pointer */
GAME_FN(0x494220, CDECLCALL, uint32_t, ThreadTable_ConstructLock, (void)) {
    return CALL(Lockable_Construct, (void *)ADDR(ThreadTable_Lock));
}

/* passes the address of a code label to a cdecl helper */
GAME_FN(0x494230, CDECLCALL, uint32_t, ThreadTable_RegisterLockExit, (void)) {
    return CALL(Exit_Register, (uint32_t)AT_ThreadTable_DestructLock);
}

/* destroys the singleton critical section at ThreadTable_Lock once */
GAME_FN(0x494240, CDECLCALL, void, ThreadTable_DestructLock, (void)) {
    uint8_t flags = ThreadTable_LockExitGuard;
    if (!(flags & 1)) {
        ThreadTable_LockExitGuard = (uint8_t)(flags | 1);
        CALL(Lockable_Destruct, &ThreadTable_Lock);
    }
}

/* enters the global critical section, bumps a counter, then leaves (tail-calls the leave function) */
GAME_FN(0x494260, CDECLCALL, uint32_t, WinApp_CountUp, (void)) {
    Lockable *section = &GAME_VAR(Lockable, ADDR(ThreadTable_Lock));
    CALL(Lockable_Enter, section);
    WinApp_Count++;
    return CALL(Lockable_Leave, section);
}

/* decrements a global counter under the critical section at ThreadTable_Lock */
GAME_FN(0x494280, CDECLCALL, uint32_t, WinApp_CountDown, (void)) {
    CALL(Lockable_Enter, (uint8_t *)&ThreadTable_Lock);
    WinApp_Count = WinApp_Count - 1;
    return CALL(Lockable_Leave, (uint8_t *)&ThreadTable_Lock);
}

/* returns a global value read under the critical section at ThreadTable_Lock */
GAME_FN(0x4942a0, CDECLCALL, uint32_t, WinApp_GetCount, (void)) {
    uint32_t count;
    CALL(Lockable_Enter, ThreadTable_Lock);
    count = WinApp_Count;
    CALL(Lockable_Leave, ThreadTable_Lock);
    return count;
}

/* records the current thread id for an app in a registry list, creating the entry if it is missing */
GAME_FN(0x4942c0, CDECLCALL, void, ThreadTable_AddApp, (WinApp *app)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    ThreadSlot *slot = (ThreadSlot *)(uintptr_t)ThreadTable_First;
    ThreadSlot *end = (ThreadSlot *)(uintptr_t)ThreadTable_Last;
    while (slot != end) {
        ThreadEntry *entry = slot->entry;
        if (entry->app == app) {
            if (entry->thread_id == 0) {
                entry->thread_id = tid;
            }
            CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
            return;
        }
        slot++;
    }
    ThreadEntry *new_entry = (ThreadEntry *)(uintptr_t)CALL(Mem_Alloc, sizeof(ThreadEntry));
    new_entry->display = NULL;
    new_entry->canvas_display = NULL;
    new_entry->object = NULL;
    new_entry->app = app;
    new_entry->thread_id = tid;
    CALL(ThreadTable_PushEntry, ADDR(ThreadTable_Entries), new_entry);
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}

/* set the value at +0xc of the thread-table entry matching the current thread id */
GAME_FN(0x494350, CDECLCALL, uint32_t, ThreadTable_SetThreadObject, (uint32_t value)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, (uint8_t *)ADDR(ThreadTable_Lock));
    ThreadSlot *slot = (ThreadSlot *)(uintptr_t)ThreadTable_First;
    ThreadSlot *end = (ThreadSlot *)(uintptr_t)ThreadTable_Last;
    for (; slot != end; slot++) {
        ThreadEntry *entry = slot->entry;
        if (entry->thread_id == tid) {
            entry->object = (void *)(uintptr_t)value;
            break;
        }
    }
    return CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}

/* sets the display of the record for the current thread, under a lock */
GAME_FN(0x4943b0, CDECLCALL, void, ThreadTable_SetDisplay, (uint32_t value)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    ThreadSlot *slot = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_First));
    ThreadSlot *end = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last));
    for (; slot != end; slot++) {
        ThreadEntry *entry = slot->entry;
        if (entry->thread_id == tid) {
            entry->display = (void *)value;
            break;
        }
    }
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}

/* clears the display of this thread's record when it shows the given one */
GAME_FN(0x494410, CDECLCALL, uint32_t, ThreadTable_ClearDisplay, (uint32_t key)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    for (ThreadSlot *slot = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_First));
         slot != GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last)); slot++) {
        ThreadEntry *entry = slot->entry;
        if (entry->thread_id == tid && entry->display == (void *)key) {
            entry->display = NULL;
        }
    }
    return CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}

/* looks up the entry for the current thread in the locked table and returns its display, or 0 if not found */
GAME_FN(0x494470, CDECLCALL, uint32_t, ThreadTable_GetDisplay, (void)) {
    ThreadSlot *slot = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_First));
    uint32_t tid = WIN32(GetCurrentThreadId);
    uint32_t result = 0;
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    ThreadSlot *end = GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last));
    if (slot != end) {
        for (;;) {
            ThreadEntry *entry = slot->entry;
            if (entry->thread_id == tid) {
                result = (uint32_t)entry->display;
                break;
            }
            slot++;
            if (slot == end) {
                CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
                return 0;
            }
        }
    }
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
    return result;
}

/* the game keeps the table's ends as plain words; these reach them as slot pointers */
static ThreadSlot *Table_First(void) {
    return GAME_VAR(ThreadSlot *, ADDR(ThreadTable_First));
}

static ThreadSlot *Table_Last(void) {
    return GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last));
}

static void Table_SetLast(ThreadSlot *last) {
    GAME_VAR(ThreadSlot *, ADDR(ThreadTable_Last)) = last;
}

static WinApp *App_From_Key(uint32_t key) {
    return (WinApp *)key;
}

/* removes the record whose app is key from the locked table, shifting the later records down
 * and letting go of the vacated tail */
GAME_FN(0x4944d0, CDECLCALL, uint32_t, ThreadTable_RemoveApp, (uint32_t key)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    ThreadSlot *slot = Table_First();
    ThreadSlot *end = Table_Last();
    while (slot != end) {
        ThreadEntry *entry = slot->entry;
        if (entry->app != App_From_Key(key)) {
            slot++;
            continue;
        }
        if (entry->thread_id == tid) {
            entry->thread_id = 0;
        }
        end = Table_Last();
        for (ThreadSlot *dst = slot + 1; dst != end; dst++) {
            ThreadSlot *prev = dst - 1;
            if (prev->entry == dst->entry) {
                prev->owns = dst->owns;
                dst->owns = 0;
            } else {
                if (prev->owns) CALL(Mem_Free, prev->entry);
                prev->owns = dst->owns;
                dst->owns = 0;
                prev->entry = dst->entry;
            }
        }
        end = Table_Last();
        if ((end - 1)->owns) CALL(Mem_Free, (end - 1)->entry);
        Table_SetLast(Table_Last() - 1);
        end = Table_Last();
    }
    return CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}

/* clears the object pointer of every registered entry that matches the given value, under the lock */
GAME_FN(0x4945d0, CDECLCALL, uint32_t, ThreadTable_ClearThreadObject, (uint32_t value)) {
    WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, (uint8_t *)ADDR(ThreadTable_Lock));
    for (ThreadSlot *slot = (ThreadSlot *)(uintptr_t)ThreadTable_First;
         slot != (ThreadSlot *)(uintptr_t)ThreadTable_Last; slot += 1) {
        ThreadEntry *entry = slot->entry;
        if (entry->object == (void *)(uintptr_t)value) {
            entry->object = NULL;
        }
    }
    return CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
}

/* The screen whose surfaces are canvases, not DirectDraw surfaces. */
GAME_FN(0x494620, CDECLCALL, uint32_t, ThreadTable_GetCanvasDisplay, (void)) {
    ThreadSlot *slot = (ThreadSlot *)(uintptr_t)ThreadTable_First;
    uint32_t tid = WIN32(GetCurrentThreadId);
    uint32_t result = 0;
    CALL(Lockable_Enter, (uint8_t *)ADDR(ThreadTable_Lock));
    ThreadSlot *end = (ThreadSlot *)(uintptr_t)ThreadTable_Last;
    while (slot != end) {
        ThreadEntry *entry = slot->entry;
        if (entry->thread_id == tid) {
            result = (uint32_t)entry->canvas_display;
            break;
        }
        slot += 1;
    }
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
    return result;
}

/* look up the current thread's entry in the thread table (under lock) and return its first field, or 0 */
GAME_FN(0x494680, CDECLCALL, uint32_t, ThreadTable_GetApp, (void)) {
    uint32_t result = 0;
    CALL(Lockable_Enter, ADDR(ThreadTable_Lock));
    uint32_t slot = ThreadTable_First;
    uint32_t thread_id = WIN32(GetCurrentThreadId);
    uint32_t last = ThreadTable_Last;
    if (slot != last) {
        for (;;) {
            uint32_t entry = FIELD(uint32_t, slot, 4);
            if (FIELD(uint32_t, entry, 0x10) == thread_id) {
                result = FIELD(uint32_t, entry, 0);
                break;
            }
            slot += 8;
            if (slot == last) {
                CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
                return 0;
            }
        }
    }
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
    return result;
}

/* 2 canvas screen, 3 DirectDraw screen, 0 neither. */
GAME_FN(0x4946e0, CDECLCALL, uint32_t, ThreadTable_GetDisplayKind, (void)) {
    if (CALL(ThreadTable_GetCanvasDisplay)) {
        return 2;
    }
    if (CALL(ThreadTable_GetDisplay)) {
        return 3;
    }
    return 0;
}

/* Asks every program to stop and waits for them. */
GAME_FN(0x494700, CDECLCALL, void, WinApp_CloseAll, (void)) {
    CALL(Lockable_Enter, (uint8_t *)ADDR(ThreadTable_Lock));
    for (ThreadSlot *slot = (ThreadSlot *)(uintptr_t)ThreadTable_First;
         slot != (ThreadSlot *)(uintptr_t)ThreadTable_Last; slot += 1) {
        WinApp *app = slot->entry->app;
        void *thread = app ? (uint8_t *)app + 4 : NULL;
        VCALL(thread, 0x18);
    }
    CALL(Lockable_Leave, ADDR(ThreadTable_Lock));
    for (;;) {
        uint32_t held = WinApp_OwnedMain;
        int32_t count = (int32_t)CALL(WinApp_GetCount);
        if (count <= (int32_t)((held != 0) + 1)) {
            break;
        }
        WIN32(Sleep, 100);
    }
    WinApp *owned = (WinApp *)(uintptr_t)WinApp_OwnedMain;
    if (owned != NULL) {
        uint8_t owns = WinApp_OwnsMain;
        WinApp_OwnsMain = 0;
        WinApp_OwnedMain = 0;
        if (owns != 0) {
            VCALL((uint8_t *)owned + 4, 0x20, 1);
        }
    }
}

/* inserts the value through Vector_InsertOwned's (owned, value) pair, then frees it if it stayed owned */
GAME_FN(0x4947a0, THISCALL, void, ThreadTable_PushEntry, (Vector *self, uint32_t arg)) {
    struct { uint8_t owned; uint8_t pad[3]; uint32_t value; } loc;
    loc.owned = (arg != 0);
    loc.value = arg;
    CALL(Vector_InsertOwned, self, self->last, 1, (uint32_t)&loc);
    if (loc.owned != 0) {
        CALL(Mem_Free, loc.value);
    }
}

/* if the slot owns its entry, free it */
GAME_FN(0x494810, THISCALL, void, ThreadTable_FreeSlot, (ThreadSlot *self)) {
    if (self->owns != 0) {
        CALL(Mem_Free, (uint32_t)self->entry);
    }
}
