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
