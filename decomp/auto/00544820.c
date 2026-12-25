#include "../types/window_finder.h"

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

GAME_FN(0x544820, THISCALL, uint32_t, WindowFinder_GetExeName,
        (WindowFinder *self, uint32_t hwnd, char *outName, uint32_t maxLen)) {
    uint32_t pid = 0;
    WIN32(GetWindowThreadProcessId, hwnd, &pid);

    uint32_t snapshot = CALL_STD(self->create_snapshot, 2, 0);
    if (snapshot == 0xffffffffu)
        return 1;

    PROCESSENTRY32 entry;
    entry.dwSize = 0x128;
    if (CALL_STD(self->process_first, snapshot, &entry) == 0) {
        WIN32(CloseHandle, snapshot);
        return 1;
    }

    uint32_t result = 1;
    for (;;) {
        if (entry.th32ProcessID == pid) {
            WIN32(lstrcpynA, outName, entry.szExeFile, maxLen);
            result = 0;
            break;
        }
        if (CALL_STD(self->process_next, snapshot, &entry) == 0)
            break;
    }
    WIN32(CloseHandle, snapshot);
    return result;
}
