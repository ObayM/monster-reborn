/* Exit function table */
#include "../decomp.h"

/* appends a value to the exit function table, growing it by 0x10 bytes when full; returns the value or 0 on failure */
GAME_FN(0x5c37fe, CDECLCALL, uint32_t, Exit_AddFunction, (uint32_t value)) {
    uint32_t ret;
    uint32_t room;
    uint32_t end;

    CALL(Crt_LockExit);
    room = CALL(Crt_Msize, Exit_TableStart);
    end = Exit_TableEnd;
    if (room < end - Exit_TableStart + 4) {
        uint32_t old_room = CALL(Crt_Msize, Exit_TableStart);
        uint32_t grown = CALL(Crt_Realloc, Exit_TableStart, old_room + 0x10);
        if (grown == 0) {
            ret = 0;
            CALL(Crt_UnlockExit);
            return ret;
        }
        int32_t moved = (int32_t)(Exit_TableEnd - Exit_TableStart);
        Exit_TableStart = grown;
        end = grown + (uint32_t)(moved >> 2) * 4;
        Exit_TableEnd = end;
    }
    *(uint32_t *)end = value;
    Exit_TableEnd += 4;
    ret = value;
    CALL(Crt_UnlockExit);
    return ret;
}

/* The C library's atexit. */
GAME_FN(0x5c387c, CDECLCALL, int, Exit_Register, (uint32_t function)) {
    uint32_t ok = CALL(Exit_AddFunction, function);
    return ok ? 0 : -1;
}

/* allocates the runtime's table of exit functions */
GAME_FN(0x5c388e, CDECLCALL, void, Exit_InitTable, (void))
{
    uint32_t table = CALL(Crt_Malloc, 0x80);
    Exit_TableStart = table;
    if (!table)
        CALL(Crt_FatalExit, 0x18);
    *GAME_VAR(uint32_t *, ADDR(Exit_TableStart)) = 0;
    Exit_TableEnd = Exit_TableStart;
}

/* CRT-style initterm: runs an optional hook, then two initializer table ranges */
GAME_FN(0x5c7004, CDECLCALL, uint32_t, Crt_RunInitializers, (void)) {
    uint32_t hook = Crt_InitHook;
    if (hook)
        CALL_CDECL(hook);
    CALL(Crt_CallAllPtrs, ADDR(Crt_ConstructorTable), 0x5eb3fc);
    return CALL(Crt_CallAllPtrs, ADDR(Crt_InitializerTable), 0x5eb3e4);
}

/* thin forwarder; passes its single argument plus two zeros to Crt_DoExit */
GAME_FN(0x5c7031, CDECLCALL, uint32_t, Crt_Exit, (uint32_t code)) {
    return CALL(Crt_DoExit, code, 0, 0);
}

/* the C library's _exit: ends the program without cleaning up */
GAME_FN(0x5c7042, CDECLCALL, uint32_t, Crt_QuickExit, (int code)) {
    return CALL(Crt_DoExit, code, 1, 0);
}

/* CRT doexit(code, quick, retcaller): runs atexit/onexit tables, then exits the process */
GAME_FN(0x5c7053, CDECLCALL, uint32_t, Crt_DoExit, (uint32_t code, int32_t quick, int32_t retcaller)) {
    CALL(Crt_LockExit);
    if (Crt_ExitDone == 1) {
        uint32_t process = WIN32(GetCurrentProcess);
        WIN32(TerminateProcess, process, code);
    }
    Crt_Exiting = 1;
    Crt_ExitFlag = (uint8_t)retcaller;
    if (quick == 0) {
        if (Exit_TableStart != 0) {
            for (uint32_t *entry = (uint32_t *)(Exit_TableEnd - 4); (uint32_t)entry >= Exit_TableStart; entry--) {
                uint32_t fn = *entry;
                if (fn != 0)
                    CALL_CDECL(fn);
            }
        }
        CALL(Crt_CallAllPtrs, ADDR(Crt_ExitPtrsA), ADDR(Crt_ExitPtrsAEnd));
    }
    CALL(Crt_CallAllPtrs, ADDR(Crt_ExitPtrsB), ADDR(Crt_ExitPtrsBEnd));
    if (retcaller != 0)
        return CALL(Crt_UnlockExit);
    Crt_ExitDone = 1;
    return WIN32(ExitProcess, code);
}

/* takes the CRT lock that guards the exit handler list */
GAME_FN(0x5c70f8, CDECLCALL, uint32_t, Crt_LockExit, (void)) {
    return CALL(Crt_Lock, 0xd);
}

/* lets go of the CRT lock that guards the exit handler list */
GAME_FN(0x5c7101, CDECLCALL, uint32_t, Crt_UnlockExit, (void)) {
    return CALL(Crt_Unlock, 0xd);
}

/* calls every non-NULL function pointer in [begin, end) with no arguments */
GAME_FN(0x5c710a, CDECLCALL, void, Crt_CallAllPtrs, (uint32_t *begin, uint32_t *end)) {
    for (; (uint32_t)begin < (uint32_t)end; begin += 1) {
        uint32_t fn = *begin;
        if (fn != 0) {
            CALL_CDECL(fn);
        }
    }
}
