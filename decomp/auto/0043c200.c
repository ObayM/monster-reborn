#include "../decomp.h"

/* std::string::append(count, ch): appends count copies of ch, unsharing COW buffers as needed */
typedef struct StdString StdString;
struct StdString {
    uint32_t field0; /* 0x00 */
    uint8_t *buf;    /* 0x04 */
    uint32_t len;    /* 0x08 */
    uint32_t cap;    /* 0x0c */
};
_Static_assert(offsetof(StdString, field0) == 0x0 && offsetof(StdString, buf) == 0x4 &&
               offsetof(StdString, len) == 0x8 && offsetof(StdString, cap) == 0xc, "StdString");

GAME_FN(0x43c200, THISCALL, StdString *, StdString_AppendFill_43c200, (StdString *self, uint32_t count, uint32_t ch)) {
    if (GAME_VAR(uint32_t, 0x5da354) - self->len <= count)
        CALL_CDECL(0x5c1ad6);
    if (count == 0)
        return self;
    uint32_t newLen = self->len + count;
    if (newLen > 0xfffffffdu)
        CALL_CDECL(0x5c1ad6);

    int needCheck = 1;
    if (self->buf != NULL) {
        uint8_t ref = self->buf[-1];
        if (ref != 0 && ref != 0xff) {
            if (newLen == 0) {
                self->buf[-1] = (uint8_t)(ref - 1);
                self->buf = NULL;
                self->len = 0;
                self->cap = 0;
                return self;
            }
            CALL_THIS(0x402aa0, self, newLen);
            needCheck = 0;
        }
    }
    if (needCheck) {
        if (newLen == 0) {
            if (self->buf == NULL)
                return self;
            CALL_THIS(0x402960, self, 0);
            return self;
        }
        if (self->cap < newLen)
            CALL_THIS(0x402aa0, self, newLen);
    }

    uint8_t fill = (uint8_t)ch;
    uint8_t *dst = self->buf + self->len;
    for (uint32_t i = 0; i < count; i++)
        dst[i] = fill;
    uint8_t *bptr = self->buf;
    self->len = newLen;
    bptr[newLen] = 0;
    return self;
}
