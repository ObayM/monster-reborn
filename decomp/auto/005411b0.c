#include "../decomp.h"

/* fills a string object (buffer pointer/len/capacity at +4/+8/+0xc) with a freshly generated temp file name */
typedef struct TempNameStr TempNameStr;
struct TempNameStr {
    uint32_t reserved;  /* 0x00 */
    char *ptr;          /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
};
_Static_assert(offsetof(TempNameStr, ptr) == 4 && offsetof(TempNameStr, len) == 8 && offsetof(TempNameStr, cap) == 0xc, "TempNameStr");

GAME_FN(0x5411b0, CDECLCALL, uint32_t, TempName_Assign_5411b0, (TempNameStr *self))
{
    char path[260];
    char name[260];

    if (CALL_STD(GAME_VAR(uint32_t, 0x5da05c), 0x104u, path) == 0)
        return 2;
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da058), path, 0x5eca44u, 0u, name) == 0)
        return 2;

    uint32_t n = 0;
    while (name[n] != '\0')
        n++;

    if (n > 0xfffffffdu)
        CALL_CDECL(0x5c1ad6);

    char *p = self->ptr;
    if (p != 0 && ((uint8_t *)p)[-1] != 0 && ((uint8_t *)p)[-1] != 0xff) {
        if (n == 0) {
            ((uint8_t *)p)[-1] = (uint8_t)(((uint8_t *)p)[-1] - 1);
            self->ptr = 0;
            self->len = 0;
            self->cap = 0;
            return 0;
        }
        CALL_THIS(0x402aa0, self, n);
    } else {
        if (n == 0) {
            CALL_THIS(0x402850, self, 1);
            return 0;
        }
        uint32_t cap = self->cap;
        if (cap > 0x1fu || cap < n) {
            CALL_THIS(0x402850, self, 1);
            CALL_THIS(0x402aa0, self, n);
        }
    }

    char *dst = self->ptr;
    for (uint32_t i = 0; i < n; i++)
        dst[i] = name[i];
    char *end = self->ptr;
    self->len = n;
    end[n] = '\0';
    return 0;
}
