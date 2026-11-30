#include "../decomp.h"

/* string object: one leading byte, then data / length / capacity */
typedef struct StrBuf541400 {
    uint8_t flag;     /* 0x00 */
    uint8_t pad[3];
    char *data;       /* 0x04 */
    uint32_t len;     /* 0x08 */
    uint32_t cap;     /* 0x0c */
} StrBuf541400;
_Static_assert(offsetof(StrBuf541400, data) == 4 && offsetof(StrBuf541400, len) == 8 && offsetof(StrBuf541400, cap) == 0xc, "StrBuf541400");

/* gets the current directory into a temporary string, passes it to Path_NormalizeGlobal, then releases the string */
GAME_FN(0x541400, CDECLCALL, void, Path_InitFromCurrentDir_541400, (void)) {
    StrBuf541400 obj;
    char buf[260];
    uint32_t n;
    uint32_t i;

    obj.flag = 0;
    CALL_STD(GAME_VAR(uint32_t, 0x5da060), 0x104, buf);
    n = 0;
    while (buf[n] != '\0') n++;
    obj.data = NULL;
    obj.len = 0;
    obj.cap = 0;
    if ((uint8_t)CALL_THIS(0x402980, &obj, n, 1) != 0) {
        char *d = obj.data;
        for (i = 0; i < n; i++) d[i] = buf[i];
        obj.len = n;
        obj.data[n] = '\0';
    }
    CALL_CDECL(0x5414e0, &obj);
    if (obj.data != NULL) {
        uint8_t c = (uint8_t)obj.data[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, obj.data - 1);
        } else {
            obj.data[-1] = (char)(c - 1);
        }
    }
}
