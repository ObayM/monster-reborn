#include "../decomp.h"

/* reads one CRLF-terminated line from the parser buffer into the output string */
typedef struct ReadLineCtx_543820 {
    uint8_t pad[8];   /* 0x00 */
    uint32_t base;    /* 0x08 */
    uint32_t limit;   /* 0x0c */
    uint32_t ptr;     /* 0x10 */
} ReadLineCtx_543820;
_Static_assert(offsetof(ReadLineCtx_543820, base) == 0x08, "base");
_Static_assert(offsetof(ReadLineCtx_543820, limit) == 0x0c, "limit");
_Static_assert(offsetof(ReadLineCtx_543820, ptr) == 0x10, "ptr");

typedef struct ReadLineOut_543820 {
    uint32_t field0;  /* 0x00 */
    uint32_t ptr;     /* 0x04 */
    uint32_t len;     /* 0x08 */
    uint32_t cap;     /* 0x0c */
} ReadLineOut_543820;
_Static_assert(offsetof(ReadLineOut_543820, ptr) == 0x04, "ptr");
_Static_assert(offsetof(ReadLineOut_543820, len) == 0x08, "len");
_Static_assert(offsetof(ReadLineOut_543820, cap) == 0x0c, "cap");

static void ReadLine_CopyForward_543820(uint32_t dst_addr, uint32_t src_addr, uint32_t n)
{
    uint8_t *d = (uint8_t *)(uintptr_t)dst_addr;
    const uint8_t *s = (const uint8_t *)(uintptr_t)src_addr;
    uint32_t dw = n >> 2;
    while (dw != 0) {
        uint32_t w = (uint32_t)s[0]
                   | ((uint32_t)s[1] << 8)
                   | ((uint32_t)s[2] << 16)
                   | ((uint32_t)s[3] << 24);
        d[0] = (uint8_t)w;
        d[1] = (uint8_t)(w >> 8);
        d[2] = (uint8_t)(w >> 16);
        d[3] = (uint8_t)(w >> 24);
        s += 4;
        d += 4;
        dw--;
    }
    uint32_t rem = n & 3;
    while (rem != 0) {
        *d++ = *s++;
        rem--;
    }
}

GAME_FN(0x543820, THISCALL, uint32_t, Parser_ReadLine_543820, (ReadLineCtx_543820 *self, ReadLineOut_543820 *out))
{
    uint32_t p = self->ptr;
    if (p == 0) {
        return 3;
    }
    uint32_t end = self->limit + self->base;
    if (p >= end) {
        return 1;
    }

    uint32_t count = 0;
    for (;;) {
        uint8_t *q = (uint8_t *)(uintptr_t)self->ptr;
        if (q[0] == 0x0d && q[1] == 0x0a) {
            break;
        }
        if (self->ptr >= end) {
            break;
        }
        self->ptr = self->ptr + 1;
        count++;
    }

    uint32_t alloc = CALL_CDECL(0x54a1d0, count + 1);
    uint32_t src = self->ptr - count;
    ReadLine_CopyForward_543820(alloc, src, count);
    *(uint8_t *)(uintptr_t)(alloc + count) = 0;

    uint32_t len = 0;
    {
        uint8_t *a = (uint8_t *)(uintptr_t)alloc;
        while (a[len] != 0) {
            len++;
        }
    }

    if (len > 0xfffffffd) {
        CALL_CDECL(0x5c1ad6);
    }

    uint32_t outptr = out->ptr;
    if (outptr != 0) {
        uint8_t c = *(uint8_t *)(uintptr_t)(outptr - 1);
        if (c != 0 && c != 0xff) {
            if (len == 0) {
                *(uint8_t *)(uintptr_t)(outptr - 1) = (uint8_t)(c - 1);
                out->ptr = 0;
                out->len = 0;
                out->cap = 0;
                goto cleanup;
            }
            goto do_resize;
        }
    }

    if (len == 0) {
        CALL_THIS(0x402850, out, 1);
        goto cleanup;
    }
    if (out->cap > 0x1f || out->cap < len) {
        CALL_THIS(0x402850, out, 1);
        goto do_resize;
    }
    goto do_copy;

do_resize:
    CALL_THIS(0x402aa0, out, len);
do_copy:
    {
        uint32_t dst = out->ptr;
        ReadLine_CopyForward_543820(dst, alloc, len);
        out->len = len;
        *(uint8_t *)(uintptr_t)(dst + len) = 0;
    }

cleanup:
    CALL_CDECL(0x54a2d0, alloc);
    self->ptr = self->ptr + 2;
    return 0;
}
