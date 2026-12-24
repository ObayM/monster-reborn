#include "../decomp.h"

/* Resolves the executable name of the process owning a window by walking the Toolhelp process list; returns 0 on match, 1 otherwise */
typedef struct {
    uint32_t dwSize;              /* 0x00 */
    uint32_t cntUsage;            /* 0x04 */
    uint32_t th32ProcessID;       /* 0x08 */
    uint32_t th32DefaultHeapID;   /* 0x0c */
    uint32_t th32ModuleID;        /* 0x10 */
    uint32_t cntThreads;          /* 0x14 */
    uint32_t th32ParentProcessID; /* 0x18 */
    int32_t  pcPriClassBase;      /* 0x1c */
    uint32_t dwFlags;             /* 0x20 */
    char     szExeFile[260];      /* 0x24 */
} PROCESSENTRY32;
_Static_assert(offsetof(PROCESSENTRY32, th32ProcessID) == 0x08, "PROCESSENTRY32.th32ProcessID");
_Static_assert(offsetof(PROCESSENTRY32, szExeFile) == 0x24, "PROCESSENTRY32.szExeFile");
_Static_assert(sizeof(PROCESSENTRY32) == 0x128, "PROCESSENTRY32.size");

typedef struct {
    uint8_t  pad[0x10];           /* 0x00 */
    uint32_t fnCreateSnapshot;    /* 0x10 */
    uint32_t fnProcessFirst;      /* 0x14 */
    uint32_t fnProcessNext;       /* 0x18 */
} ProcEnumerator;
_Static_assert(offsetof(ProcEnumerator, fnCreateSnapshot) == 0x10, "ProcEnumerator.fnCreateSnapshot");
_Static_assert(offsetof(ProcEnumerator, fnProcessFirst) == 0x14, "ProcEnumerator.fnProcessFirst");
_Static_assert(offsetof(ProcEnumerator, fnProcessNext) == 0x18, "ProcEnumerator.fnProcessNext");

GAME_FN(0x544820, THISCALL, uint32_t, FindWindowProcessName_544820,
        (ProcEnumerator *self, uint32_t hwnd, char *outName, uint32_t maxLen)) {
    uint32_t pid = 0;
    uint32_t result = 1;
    PROCESSENTRY32 pe;
    uint32_t snapshot;

    CALL_STD(GAME_VAR(uint32_t, 0x5da304), hwnd, &pid); /* GetWindowThreadProcessId */
    snapshot = CALL_STD(self->fnCreateSnapshot, 2u, 0u);
    if (snapshot == 0xffffffffu) {
        return result;
    }
    pe.dwSize = 0x128;
    if (CALL_STD(self->fnProcessFirst, snapshot, &pe) == 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), snapshot); /* CloseHandle */
        return result;
    }
    for (;;) {
        if (pe.th32ProcessID == pid) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da07c), outName, pe.szExeFile, maxLen); /* lstrcpynA */
            result = 0;
            break;
        }
        if (CALL_STD(self->fnProcessNext, snapshot, &pe) == 0) {
            break;
        }
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), snapshot); /* CloseHandle */
    return result;
}
