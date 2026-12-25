#include "../decomp.h"

/* temporary string object as laid out on the stack: allocator byte, then ptr/len/cap */
typedef struct TmpStr {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];
    uint8_t *ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} TmpStr;
_Static_assert(offsetof(TmpStr, ptr) == 4 && offsetof(TmpStr, len) == 8 && offsetof(TmpStr, cap) == 0xc, "TmpStr");

/* formats a printf-style message into a temporary string and assigns it to the string object dest */
GAME_FN(0x5450c0, CDECLCALL, void, String_Format, (uint32_t dest, const char *fmt)) {
    char buf[512];
    TmpStr formatted;

    WIN32(wvsprintfA, buf, fmt, STACK_ARGS(uint32_t, 2));
    formatted.alloc = 0;
    uint32_t n = 0;
    while (buf[n] != '\0') n++;
    formatted.ptr = NULL;
    formatted.len = 0;
    formatted.cap = 0;
    if ((uint8_t)CALL(String_Reserve, &formatted, n, 1) != 0) {
        for (uint32_t i = 0; i < n; i++) formatted.ptr[i] = (uint8_t)buf[i];
        formatted.len = n;
        formatted.ptr[n] = 0;
    }
    CALL(String_Assign, dest, &formatted);
    /* let go of the buffer, the way the string destructor does */
    if (formatted.ptr != NULL) {
        uint8_t users = formatted.ptr[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, formatted.ptr - 1);
        } else {
            formatted.ptr[-1] = (uint8_t)(users - 1);
        }
    }
}
