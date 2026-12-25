/* Terminate and abort */
#include "../decomp.h"

/* Reached when a pure virtual function is called. */
GAME_FN(0x5c3c24, CDECLCALL, uint32_t, Crt_PureCall, (void)) {
    return CALL(Crt_FatalExit, 0x19);
}

/* the C library's terminate: runs the program's own handler if it set one, then aborts */
GAME_FN(0x5c6eba, CDECLCALL, uint32_t, Crt_Terminate, (void)) {
    if (FIELD(uint32_t, CALL(Crt_GetPtd), 0x60))
        CALL_CDECL(FIELD(uint32_t, CALL(Crt_GetPtd), 0x60));
    return CALL(Crt_Abort);
}

/* the C library: exception data makes no sense, so the program ends */
GAME_FN(0x5c6f1b, CDECLCALL, uint32_t, Crt_Inconsistency, (void)) {
    if (Crt_InconsistencyHandler)
        CALL_CDECL(Crt_InconsistencyHandler);
    return CALL(Crt_Terminate);
}

/* unhandled-exception filter: recognizes C++ exceptions, otherwise forwards to the previous filter */
GAME_FN(0x5ca1e5, STDCALL, uint32_t, Crt_CxxUnhandledExceptionFilter, (uint32_t param)) {
    uint32_t rec = *(uint32_t *)param;
    if (*(uint32_t *)rec == 0xE06D7363u &&
        *(uint32_t *)(rec + 0x10) == 3u &&
        *(uint32_t *)(rec + 0x14) == 0x19930520u) {
        return CALL_STD(AT_Crt_Terminate, param);
    }

    uint32_t fn = Crt_OldExceptionFilter;
    if (fn != 0 && CALL(Memory_IsValidCodePointer, fn) != 0) {
        return CALL_STD(Crt_OldExceptionFilter, param);
    }
    return 0;
}

/* puts Crt_CxxUnhandledExceptionFilter in as the unhandled exception filter and keeps the old one */
GAME_FN(0x5ca22b, CDECLCALL, void, Crt_SetExceptionFilter, (void)) {
    Crt_OldExceptionFilter = WIN32(SetUnhandledExceptionFilter, AT_Crt_CxxUnhandledExceptionFilter);
}

/* puts the old unhandled exception filter back */
GAME_FN(0x5ca23c, CDECLCALL, uint32_t, Crt_RestoreExceptionFilter, (void)) {
    return WIN32(SetUnhandledExceptionFilter, Crt_OldExceptionFilter);
}

/* runs a scripted callback between two marker calls when a mode flag selects it */
GAME_FN(0x5ccc20, CDECLCALL, uint32_t, Crt_ErrorBanner, (void)) {
    uint32_t result = Crt_ErrorMode;
    if (result == 1 || (result == 0 && Crt_AppType == 1)) {
        CALL(Runtime_ErrorReport, 0xfc);
        uint32_t handler = Crt_ErrorHandler;
        if (handler != 0) {
            CALL_CDECL(handler);
        }
        result = CALL(Runtime_ErrorReport, 0xff);
    }
    return result;
}

/* reports a CRT runtime error code: writes its message to stdout for console apps,
   otherwise shows the standard "Runtime Error!" message box with the program path */
GAME_FN(0x5ccc59, CDECLCALL, void, Runtime_ErrorReport, (uint32_t code)) {
    uint32_t *entry;
    uint32_t idx;
    uint32_t mode;
    uint32_t len;
    uint32_t handle;
    char path[260];
    char msg[160];
    char *prog;
    const char *text;

    /* look up the code in the table of runtime error messages (code, text pairs) */
    idx = 0;
    entry = (uint32_t *)ADDR(Except_ActTable);
    do {
        if (code == *entry) break;
        entry += 2;
        idx++;
    } while ((int32_t)(uint32_t)entry < ADDR(ExtFloat_DoubleFlag));

    if (code != *(uint32_t *)(ADDR(Except_ActTable) + idx * 8))
        return;

    mode = Crt_ErrorMode;
    if (mode == 1 || (mode == 0 && Crt_AppType == 1)) {
        text = *(const char **)(ADDR(Except_MessageTable) + idx * 8);
        len = CALL(Crt_StrLen, text);
        handle = WIN32(GetStdHandle, 0xfffffff4u);
        WIN32(WriteFile, handle, text, len, &code, 0);
        return;
    }

    if (code == 0xfc)
        return;

    if (WIN32(GetModuleFileNameA, 0, path, 0x104) == 0) {
        CALL(Crt_StrCopy, path, STR(0x5de894, "<program name unknown>"));
    }

    prog = path;
    len = CALL(Crt_StrLen, path);
    if (len + 1 > 0x3c) {
        len = CALL(Crt_StrLen, path);
        prog = path + len - 0x3b;
        CALL(Crt_StrNCopy, prog, STR(0x5de890, "..."), 3);
    }

    CALL(Crt_StrCopy, msg, STR(0x5de874, "Runtime Error!\n\nProgram: "));
    CALL(Crt_StrAppend, msg, prog);
    CALL(Crt_StrAppend, msg, ADDR(Runtime_NewlineCrLf));
    CALL(Crt_StrAppend, msg, *(const char **)(ADDR(Except_MessageTable) + idx * 8));
    CALL(Crt_ShowMessageBox, msg, STR(0x5de848, "Microsoft Visual C++ Runtime Library"), 0x12010);
}

/* returns nonzero if the memory range is readable */
GAME_FN(0x5ccdac, CDECLCALL, uint32_t, Memory_IsReadable, (void *ptr, uint32_t size)) {
    return WIN32(IsBadReadPtr, ptr, size) ? 0 : 1;
}

/* returns nonzero if the given memory range is writable */
GAME_FN(0x5ccdc8, CDECLCALL, uint32_t, Mem_IsWritable, (void *ptr, uint32_t size)) {
    return WIN32(IsBadWritePtr, ptr, size) ? 0 : 1;
}

/* returns 1 if the given address is a valid code pointer, 0 otherwise */
GAME_FN(0x5ccde4, CDECLCALL, uint32_t, Memory_IsValidCodePointer, (uint32_t fnptr)) {
    return WIN32(IsBadCodePtr, fnptr) ? 0 : 1;
}

/* prints the message, raises SIGABRT and exits */
GAME_FN(0x5ccdfc, CDECLCALL, void, Crt_Abort, (void)) {
    CALL(Runtime_ErrorReport, 0xa);
    CALL(Signal_Raise, 0x16);
    CALL(Crt_QuickExit, 3);
}

GAME_FN(0x5cd4ee, CDECLCALL, uint32_t, Crt_FloatNotLoaded, (void)) {
    return CALL(Crt_FatalExit, 0x2);
}

/* lazily loads user32 message-box APIs and displays a message box on the active popup window */
GAME_FN(0x5ce62f, CDECLCALL, uint32_t, Crt_ShowMessageBox, (uint32_t text, uint32_t caption, uint32_t flags)) {
    if (Win_MessageBox == 0) {
        uint32_t module = WIN32(LoadLibraryA, STR(0x5dea18, "user32.dll"));
        if (module == 0) {
            return 0;
        }

        uint32_t proc = WIN32(GetProcAddress, module, STR(0x5dea0c, "MessageBoxA"));
        Win_MessageBox = proc;
        if (proc == 0) {
            return 0;
        }

        Win_GetActiveWindow =
            WIN32(GetProcAddress, module, STR(0x5de9fc, "GetActiveWindow"));
        Win_GetLastActivePopup =
            WIN32(GetProcAddress, module, STR(0x5de9e8, "GetLastActivePopup"));
    }

    uint32_t window = 0;
    if (Win_GetActiveWindow != 0) {
        window = CALL_STD(Win_GetActiveWindow);
        if (window != 0 && Win_GetLastActivePopup != 0) {
            window = CALL_STD(Win_GetLastActivePopup, window);
        }
    }

    return CALL_STD(Win_MessageBox, window, text, caption, flags);
}
