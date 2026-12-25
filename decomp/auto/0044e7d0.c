#include "../decomp.h"

/* COW string buffer object reached at this+0x18; ptr has a reference-count byte at ptr[-1] */
typedef struct StrObj {
    uint32_t field00; /* 0x00 */
    uint8_t *ptr;     /* 0x04 */
    uint32_t len;     /* 0x08 */
    uint32_t cap;     /* 0x0c */
} StrObj;
_Static_assert(offsetof(StrObj, ptr) == 4 && offsetof(StrObj, len) == 8 && offsetof(StrObj, cap) == 0xc, "StrObj");

typedef struct OuterObj {
    uint8_t pad00[0x18];
    StrObj str;       /* 0x18 */
} OuterObj;
_Static_assert(offsetof(OuterObj, str) == 0x18, "OuterObj");

static uint32_t str_len32(const uint8_t *p)
{
    uint32_t n = 0;
    while (p[n] != 0) {
        ++n;
    }
    return n;
}

/* erase one character at position pos from the string at this+0x18, then notify the owner */
GAME_FN(0x44e7d0, THISCALL, uint32_t, TextInput_EraseChar, (OuterObj *self, uint32_t pos))
{
    int32_t len0 = (int32_t)self->str.len;
    if ((int32_t)pos >= len0) {
        return (uint32_t)len0;
    }

    StrObj *str = &self->str;
    uint32_t ebx = 1;
    if (self->str.len < pos) {
        CALL(String_ThrowOutOfRange);
    }

    uint8_t *ptr = str->ptr;
    uint32_t edi = 0;
    if (ptr != NULL) {
        uint8_t rc = ptr[-1];
        if (rc != 0 && rc != 0xff) {
            ptr[-1] = (uint8_t)(rc - 1);
            str->ptr = NULL;
            str->len = 0;
            str->cap = 0;
            uint32_t n = str_len32(ptr);
            CALL(String_AssignN, str, ptr, n);
            edi = 0;
        }
    }

    uint32_t eax = str->len;
    uint32_t ecx = eax - pos;
    if (ecx < 1) {
        ebx = ecx;
        if (ebx <= edi) {
            return CALL(TextInput_SetText, self, str);
        }
    }

    {
        uint8_t *p = str->ptr;
        uint32_t count = eax - ebx - pos;
        CALL(Mem_MoveBytes, p + pos, p + ebx + pos, count);
    }

    edi = str->len - ebx;
    if (edi > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }

    uint8_t *pcur = str->ptr;
    if (pcur != NULL) {
        uint8_t rc = pcur[-1];
        if (rc != 0 && rc != 0xff) {
            if (edi == 0) {
                pcur[-1] = (uint8_t)(rc - 1);
                CALL(String_Tidy, str, 0);
                return CALL(TextInput_SetText, self, str);
            }
            CALL(String_Grow, str, edi);
            goto set_len_44e8d5;
        }
    }

    if (edi != 0) {
        if (str->cap < edi) {
            CALL(String_Grow, str, edi);
        }
        goto set_len_44e8d5;
    }

    if (pcur == NULL) {
        return CALL(TextInput_SetText, self, str);
    }
    str->len = 0;
    pcur[0] = 0;
    return CALL(TextInput_SetText, self, str);

set_len_44e8d5:
    {
        uint8_t *p2 = str->ptr;
        str->len = edi;
        p2[edi] = 0;
    }
    return CALL(TextInput_SetText, self, str);
}
