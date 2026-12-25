/* Bringing a program's window to the front */
#include "../types/window_finder.h"

GAME_EMPTY_INIT(0x544560, WindowFinder_StaticInit1)
GAME_EMPTY_INIT(0x544590, WindowFinder_StaticInit2)

/* lets go of a string's text, the way Text_Release does */
static inline void DropText(uint8_t *text) {
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
}

/* Keeps the file name of the path (without its folders) in this finder, then looks for the other copy's window. */
GAME_FN(0x5445c0, THISCALL, uint32_t, WindowFinder_ActivateByExePath, (WindowFinder *self, char *path)) {
    String full_path, file_name;

    if (CALL(WindowFinder_LoadToolhelp, self) != 0)
        return 1;

    full_path.alloc = (uint8_t)(uint32_t)path;
    uint32_t length = 0;
    while (path[length] != 0)
        length++;
    String_Reset(&full_path);
    if ((uint8_t)CALL(String_Reserve, &full_path, length, 1) != 0) {
        char *to = full_path.text;
        for (uint32_t i = 0; i < length; i++)
            to[i] = path[i];
        CALL(String_SetLength, &full_path, length);
    }

    uint32_t stripped = CALL(Path_StripDir, &file_name, &full_path);
    CALL(String_AssignSub, self, stripped, 0, String_NoPosition);

    DropText((uint8_t *)file_name.text);
    uint8_t *text = (uint8_t *)full_path.text;
    String_Reset(&file_name);
    DropText(text);
    String_Reset(&full_path);

    return CALL(WindowFinder_EnumWindows, self);
}

/* runs EnumWindows with callback at WindowFinder_OnWindow, returning non-zero if it succeeded */
GAME_FN(0x544710, THISCALL, int32_t, WindowFinder_EnumWindows, (WindowFinder *self)) {
    return WIN32(EnumWindows, AT_WindowFinder_OnWindow, self) != 0;
}

/* forwards one stack argument to a thiscall method */
GAME_FN(0x544730, STDCALL, uint32_t, WindowFinder_OnWindow, (uint32_t hwnd, uint32_t self)) {
    return CALL(WindowFinder_ActivateIfSameExe, self, hwnd);
}

/* compares a window's title against the stored exe name; if it matches, activates the window and returns 0, else 1 */
GAME_FN(0x544750, THISCALL, uint32_t, WindowFinder_ActivateIfSameExe, (WindowFinder *self, uint32_t hwnd)) {
    char title[260];
    if (CALL(WindowFinder_GetExeName, self, hwnd, title, 260) == 0) {
        const char *exe_name = String_Text(&self->exe_name);
        if (WIN32(lstrcmpA, exe_name, title) == 0) {
            WIN32(ShowWindow, hwnd, 1);
            WIN32(SetForegroundWindow, hwnd);
            return 0;
        }
    }
    return 1;
}

/* resolves the Toolhelp32 process-snapshot APIs; returns 0 when all three are available, else 1 */
GAME_FN(0x5447c0, THISCALL, uint32_t, WindowFinder_LoadToolhelp, (WindowFinder *self)) {
    uint32_t kernel32 = WIN32(GetModuleHandleA, STR(0x5ecab4, "KERNEL32.DLL"));
    if (kernel32 != 0) {
        uint32_t get_proc_address = IMPORT(GetProcAddress);
        self->create_snapshot = CALL_STD(get_proc_address, kernel32, STR(0x5eca98, "CreateToolhelp32Snapshot"));
        self->process_first = CALL_STD(get_proc_address, kernel32, STR(0x5eca88, "Process32First"));
        self->process_next = CALL_STD(get_proc_address, kernel32, STR(0x5eca78, "Process32Next"));
    }

    if (self->process_first != 0 && self->process_next != 0 && self->create_snapshot != 0)
        return 0;
    return 1;
}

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
