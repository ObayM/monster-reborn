#include "../decomp.h"

typedef struct LocalString {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    uint32_t ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
    uint32_t extra;     /* 0x10 */
} LocalString;
_Static_assert(offsetof(LocalString, alloc) == 0 && offsetof(LocalString, ptr) == 4 &&
               offsetof(LocalString, len) == 8 && offsetof(LocalString, cap) == 0xc &&
               offsetof(LocalString, extra) == 0x10, "LocalString");

/* initializes the output string from a global string, lazily building the current-directory path if needed */
GAME_FN(0x5412d0, CDECLCALL, uint8_t *, Path_GetCurrentDir, (uint8_t *out)) {
    LocalString s;
    char buf[260];

    s.extra = 0;
    if (Path_CurrentDirLength == 0) {
        uint32_t length = 0;
        uint32_t ok;

        WIN32(GetCurrentDirectoryA, 0x104, buf);
        s.alloc = ORIG_STACK(uint8_t, 0x0b);
        while (buf[length] != 0) length++;

        s.ptr = 0;
        s.len = 0;
        s.cap = 0;

        ok = CALL(String_Reserve, (uint8_t *)&s, length, 1);
        if ((uint8_t)ok != 0) {
            uint32_t i;
            char *text = (char *)s.ptr;
            for (i = 0; i < length; i++) text[i] = buf[i];
            s.len = length;
            text[length] = 0;
        }

        CALL(Path_SetCurrentDir, &s);

        /* the written-out Text_Release */
        if (s.ptr != 0) {
            uint8_t *block = (uint8_t *)s.ptr - 1;
            uint8_t users = *block;
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, block);
            } else {
                *block = (uint8_t)(users - 1);
            }
        }
        /* the written-out String_Reset */
        s.ptr = 0;
        s.len = 0;
        s.cap = 0;
    }

    out[0] = Path_CurrentDir;
    FIELD(uint32_t, out, 4) = 0;
    FIELD(uint32_t, out, 8) = 0;
    FIELD(uint32_t, out, 0xc) = 0;
    CALL(String_AssignSub, out, ADDR(Path_CurrentDir), 0, String_NoPosition);
    return out;
}
