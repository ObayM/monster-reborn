/* Exception filter for signals */
#include "../decomp.h"

/* one entry of the exception action table */
struct XcptAction {
    uint32_t code;     /* the NTSTATUS code this entry covers */
    uint32_t sig;      /* the signal raised for it, 8 = SIGFPE */
    uint32_t handler;  /* the handler to call, 0 when none is installed */
};

/* the part of the CRT's per-thread data this handler touches */
struct CrtThreadData {
    uint8_t unused[0x50];
    uint32_t *xcpt_table;    /* 0x50  the exception action table */
    uint32_t xcpt_pointers;  /* 0x54  the EXCEPTION_POINTERS of the active exception */
    uint32_t fpe_code;       /* 0x58  the _FPE_ code handed to SIGFPE handlers */
};

/* MSVC exception handler: locates the active handler record and dispatches the filter or handler. */
GAME_FN(0x5cc618, CDECLCALL, int32_t, Except_Handle, (uint32_t key, uint32_t pointers)) {
    struct CrtThreadData *ptd = (struct CrtThreadData *)CALL(Crt_GetPtd);
    struct XcptAction *entry = (struct XcptAction *)CALL(Except_FindEntry, key, ptd->xcpt_table);

    if (entry == NULL) {
        return (int32_t)WIN32(UnhandledExceptionFilter, pointers);
    }

    uint32_t handler = entry->handler;
    if (handler == 0) {
        return (int32_t)WIN32(UnhandledExceptionFilter, pointers);
    }

    if (handler == 5) {
        entry->handler = 0;
        return 1;
    }

    if (handler == 1) {
        return -1;
    }

    uint32_t saved_pointers = ptd->xcpt_pointers;
    ptd->xcpt_pointers = pointers;

    uint32_t sig = entry->sig;
    if (sig == 8) {
        /* SIGFPE: clear the installed handlers of the float entries, then map the status code */
        for (uint32_t i = Except_FirstMathEntry; (int32_t)i < (int32_t)(Except_FirstMathEntry + Except_MathEntryCount); i++) {
            uint32_t *table = ptd->xcpt_table;
            table[i * 3 + 2] = 0;
        }

        uint32_t old_fpe_code = ptd->fpe_code;
        switch (entry->code) {
        case 0xc000008d: ptd->fpe_code = 0x82; break;  /* denormal operand */
        case 0xc000008e: ptd->fpe_code = 0x83; break;  /* divide by zero */
        case 0xc000008f: ptd->fpe_code = 0x86; break;  /* inexact result */
        case 0xc0000090: ptd->fpe_code = 0x81; break;  /* invalid operation */
        case 0xc0000091: ptd->fpe_code = 0x84; break;  /* overflow */
        case 0xc0000092: ptd->fpe_code = 0x8a; break;  /* stack check */
        case 0xc0000093: ptd->fpe_code = 0x85; break;  /* underflow */
        }

        CALL_CDECL(handler, 8, ptd->fpe_code);
        ptd->fpe_code = old_fpe_code;
    } else {
        entry->handler = 0;
        CALL_CDECL(handler, sig);
    }

    ptd->xcpt_pointers = saved_pointers;
    return -1;
}

/* scans a table of 12-byte entries for the first whose key field matches */
GAME_FN(0x5cc756, CDECLCALL, uint32_t *, Except_FindEntry, (uint32_t key, uint32_t *base)) {
    uint32_t count = Except_TableCount;
    uint32_t *entry = base;
    uint32_t *end = (uint32_t *)((uint32_t)base + count * 12);

    if (*entry != key) {
        do {
            entry = (uint32_t *)((uint32_t)entry + 12);
            if ((uint32_t)entry >= (uint32_t)end)
                break;
        } while (*entry != key);
    }

    if ((uint32_t)entry >= (uint32_t)end || *entry != key)
        return NULL;
    return entry;
}

/* the C library's raise(): calls the handler set for a signal */
GAME_FN(0x5ce6b8, CDECLCALL, int, Signal_Raise, (int signal)) {
    uint32_t *slot;
    uint32_t thread = 0, saved_info = 0, saved_code = 0;
    int locked = 1, error = 0;

    switch (signal) {
    case 2:  slot = &Signal_SigintHandler; break;  /* SIGINT */
    case 15: slot = &Signal_SigtermHandler; break;  /* SIGTERM */
    case 21: slot = &Signal_SigbreakHandler; break;  /* SIGBREAK */
    case 22: slot = &Signal_SigabrtHandler; break;  /* SIGABRT */
    case 4:  /* SIGILL, SIGFPE, SIGSEGV keep per-thread actions and pass extra state */
    case 8:
    case 11:
        thread = CALL(Crt_GetPtd);
        slot = (uint32_t *)(CALL(Signal_FindAction, signal, FIELD(uint32_t, thread, 0x50)) + 8);
        locked = 0;
        error = 1;
        break;
    default:
        return -1;
    }

    uint32_t handler = *slot;
    if (locked) CALL(Crt_Lock, 1);

    if (handler == 1) {  /* SIG_IGN */
        if (locked) CALL(Crt_Unlock, 1);
        return 0;
    }
    if (handler == 0) {  /* SIG_DFL */
        if (locked) CALL(Crt_Unlock, 1);
        CALL(Crt_QuickExit, 3);
    }

    if (error) {
        saved_info = FIELD(uint32_t, thread, 0x54);
        FIELD(uint32_t, thread, 0x54) = 0;
    }
    if (signal == 8) {
        saved_code = FIELD(uint32_t, thread, 0x58);
        FIELD(uint32_t, thread, 0x58) = 0x8c;
        for (int i = GAME_VAR(int, ADDR(Except_FirstMathEntry));
             i < GAME_VAR(int, ADDR(Except_FirstMathEntry)) + GAME_VAR(int, ADDR(Except_MathEntryCount));
             i++)
            FIELD(uint32_t, FIELD(uint32_t, thread, 0x50), i * 12 + 8) = 0;
    } else {
        *slot = 0;
    }
    if (locked) CALL(Crt_Unlock, 1);

    if (signal == 8) CALL_CDECL(handler, 8, FIELD(uint32_t, thread, 0x58));
    else CALL_CDECL(handler, signal);

    if (error) FIELD(uint32_t, thread, 0x54) = saved_info;
    if (signal == 8) FIELD(uint32_t, thread, 0x58) = saved_code;
    return 0;
}

/* finds the table entry (12 bytes each) whose second dword equals key, returning its address or 0 */
GAME_FN(0x5ce83a, CDECLCALL, uint32_t, Signal_FindAction, (uint32_t key, uint32_t base)) {
    uint32_t count = Except_TableCount;
    uint32_t end = base + count * 12u;
    uint32_t entry = base;

    if (*(uint32_t *)(uintptr_t)(base + 4) != key) {
        do {
            entry += 12u;
            if (entry >= end)
                break;
        } while (*(uint32_t *)(uintptr_t)(entry + 4) != key);
    }

    if (entry >= end || *(uint32_t *)(uintptr_t)(entry + 4) != key)
        return 0;
    return entry;
}
