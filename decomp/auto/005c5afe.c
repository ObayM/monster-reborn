#include "../decomp.h"

typedef struct StrDesc49 StrDesc49;
struct StrDesc49 {
    char *begin;      /* 0x00 */
    uint32_t length;  /* 0x04 */
    char *end;        /* 0x08 */
    uint32_t tag;     /* 0x0c */
};
_Static_assert(offsetof(StrDesc49, length) == 4 && offsetof(StrDesc49, end) == 8 &&
               offsetof(StrDesc49, tag) == 0xc, "StrDesc49");

/* The C library's sscanf. */
GAME_FN(0x5c5afe, CDECLCALL, uint32_t, Crt_ScanString, (char *string, uint32_t format, uint32_t firstArg)) {
    StrDesc49 desc;

    desc.tag = 0x49;
    desc.end = string;
    desc.begin = string;
    desc.length = CALL(Crt_StrLen, string);
    return CALL(Scan_Input, &desc, format, STACK_ARGS(uint32_t, 2));
}
