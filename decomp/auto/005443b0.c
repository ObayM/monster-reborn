#include "../decomp.h"

/* copies a string, appends a character when reserve succeeds, then initializes the output string from the copy */
typedef struct Str16_5443b0 {
    uint8_t first;      /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    uint32_t data;      /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} Str16_5443b0;
_Static_assert(offsetof(Str16_5443b0, data) == 0x04 &&
               offsetof(Str16_5443b0, len) == 0x08 &&
               offsetof(Str16_5443b0, cap) == 0x0c &&
               sizeof(Str16_5443b0) == 0x10, "Str16_5443b0");

typedef struct LocalStr_5443b0 {
    uint32_t prefix;    /* 0x00 */
    Str16_5443b0 str;   /* 0x04 */
} LocalStr_5443b0;
_Static_assert(offsetof(LocalStr_5443b0, str) == 0x04, "LocalStr_5443b0");

GAME_FN(0x5443b0, CDECLCALL, uint8_t *, String_CopyAppendChar,
        (uint8_t *param1, uint8_t *param2, uint32_t param3))
{
    LocalStr_5443b0 local;
    Str16_5443b0 *s = &local.str;
    Str16_5443b0 *out = (Str16_5443b0 *)param1;
    uint32_t npos = GAME_VAR(uint32_t, String_NoPosition);
    uint8_t first = *param2;

    s->first = first;
    local.prefix = 0;
    s->data = 0;
    s->len = 0;
    s->cap = 0;

    CALL(String_AssignSub, s, param2, 0, npos);

    uint32_t max_len = GAME_VAR(uint32_t, String_NoPosition);
    if ((uint32_t)(max_len - s->len) <= 1)
        CALL(Xlen_5c1ad6);

    uint32_t new_len = s->len + 1;
    if (CALL(StrBuf_Reserve, s, new_len, 0) & 0xff) {
        uint32_t data1 = s->data;
        uint32_t len1 = s->len;
        *(uint8_t *)(data1 + len1) = (uint8_t)param3;

        uint32_t data2 = s->data;
        s->len = new_len;
        *(uint8_t *)(data2 + new_len) = 0;
    }

    uint8_t first_copy = s->first;
    out->first = first_copy;
    out->data = 0;
    out->len = 0;
    out->cap = 0;

    CALL(String_AssignSub, out, s, 0, GAME_VAR(uint32_t, String_NoPosition));

    uint32_t data = s->data;
    if (data != 0) {
        uint8_t *ref = (uint8_t *)(data - 1);
        uint8_t value = *ref;
        if (value == 0 || value == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            *ref = (uint8_t)(value - 1);
        }
    }

    return param1;
}
