#include "../decomp.h"

typedef struct DStr_40f300 DStr_40f300;
struct DStr_40f300 {
    char c;         /* 0x00 */
    char pad[3];
    char *ptr;      /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t cap;   /* 0x0c */
};
_Static_assert(offsetof(DStr_40f300, ptr) == 4 && offsetof(DStr_40f300, len) == 8 && offsetof(DStr_40f300, cap) == 0xc, "DStr_40f300");

static void DStr_Append_40f300(DStr_40f300 *o, const char *s) {
    uint32_t n = 0;
    while (s[n] != 0) n++;
    if (GAME_VAR(uint32_t, String_NoPosition) - o->len <= n) {
        CALL(Xlen_5c1ad6);
    }
    if (n != 0) {
        uint32_t newlen = o->len + n;
        if ((uint8_t)CALL(StrBuf_Reserve, o, newlen, 0) != 0) {
            char *d = o->ptr + o->len;
            uint32_t i;
            for (i = 0; i < n; i++) d[i] = s[i];
            o->len = newlen;
            o->ptr[newlen] = 0;
        }
    }
}

/* builds "Audio/" + language dir + separator + name into a temp string, assigns it to out, returns out */
GAME_FN(0x40f300, CDECLCALL, char *, sub_40f300, (char *out, int32_t idx)) {
    DStr_40f300 o;
    uint32_t i;
    uint32_t n = 0;
    const char *base = (const char *)STR(0x5eb638, "Audio/");
    uint8_t rc;

    o.c = (char)idx;
    o.ptr = 0;
    o.len = 0;
    o.cap = 0;
    while (base[n] != 0) n++;
    CALL(String_AssignN, &o, base, n);

    i = CALL(sub_40f2d0);
    DStr_Append_40f300(&o, (const char *)GAME_VAR(uint32_t, 0x5eb604 + i * 4));
    DStr_Append_40f300(&o, (const char *)0x5eb634);
    DStr_Append_40f300(&o, (const char *)GAME_VAR(uint32_t, 0x5ec68c + (uint32_t)idx * 4));

    *out = o.c;
    CALL(RefString_Release, out, 0);
    CALL(String_AssignSub, out, &o, 0, GAME_VAR(uint32_t, String_NoPosition));

    if (o.ptr != 0) {
        rc = (uint8_t)o.ptr[-1];
        if (rc != 0 && rc != 0xff) {
            o.ptr[-1] = (char)(rc - 1);
            return out;
        }
        CALL(Mem_Free, o.ptr - 1);
    }
    return out;
}
