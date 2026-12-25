#include "../decomp.h"

/* string object: one leading byte, then data / length / capacity */
typedef struct TempString {
    uint8_t flag;     /* 0x00 */
    uint8_t pad[3];
    char *data;       /* 0x04 */
    uint32_t len;     /* 0x08 */
    uint32_t cap;     /* 0x0c */
} TempString;
_Static_assert(offsetof(TempString, data) == 4 && offsetof(TempString, len) == 8 && offsetof(TempString, cap) == 0xc, "TempString");

/* gets the current directory into a temporary string, passes it to Path_SetCurrentDir, then releases the string */
GAME_FN(0x541400, CDECLCALL, void, Path_UpdateCurrentDir, (void)) {
    TempString dir;
    char buf[260];
    uint32_t count;
    uint32_t i;

    dir.flag = 0;
    WIN32(GetCurrentDirectoryA, 0x104, buf);
    count = 0;
    while (buf[count] != '\0') count++;
    dir.data = NULL;
    dir.len = 0;
    dir.cap = 0;
    if ((uint8_t)CALL(String_Reserve, &dir, count, 1) != 0) {
        char *text = dir.data;
        for (i = 0; i < count; i++) text[i] = buf[i];
        dir.len = count;
        dir.data[count] = '\0';
    }
    CALL(Path_SetCurrentDir, &dir);
    if (dir.data != NULL) {
        uint8_t users = (uint8_t)dir.data[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, dir.data - 1);
        } else {
            dir.data[-1] = (char)(users - 1);
        }
    }
}
