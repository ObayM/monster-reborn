#include "../decomp.h"

static uint32_t StrLen_45a0b0(const uint8_t *s) {
    const uint8_t *p = s;
    while (*p != 0) {
        p++;
    }
    return (uint32_t)(p - s);
}

static void CopyBytes_45a0b0(uint8_t *dst, const uint8_t *src, uint32_t n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

static void ReleaseRef_45a0b0(uint8_t *ptr) {
    if (ptr != 0) {
        uint8_t ref = *(ptr - 1);
        if (ref == 0 || ref == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)(ptr - 1));
        } else {
            *(ptr - 1) = (uint8_t)(ref - 1);
        }
    }
}

/* Reads text entries, builds each line in a temporary string, and dispatches it through a virtual method */
GAME_FN(0x45a0b0, THISCALL, void, Text_ParseEntries_45a0b0, (uint8_t *self, uint32_t count))
{
    /* laid out like the original's frame: a string length that runs past ch reads on into str */
    struct {
        uint8_t pad[3];
        uint8_t in_word;
        uint32_t ch;
        uint32_t str[4];   /* allocator byte, buffer, size, capacity */
    } f;

    if (*(uint8_t *)(self + 0x3c4) == 0) {
        return;
    }
    if (count == 0) {
        return;
    }

    for (;;) {
        uint32_t r;

        *(uint8_t *)f.str = (uint8_t)count;
        f.str[1] = 0;
        uint32_t slen = StrLen_45a0b0((const uint8_t *)0x5f23d4);
        f.str[2] = 0;
        f.str[3] = 0;
        CALL_THIS(0x412b10, f.str, 0x5f23d4u, slen);

        f.ch = 0;
        f.in_word = 0;
        r = CALL_THIS(0x45a610, self, &f.ch);

        if (r == 2) {
            *(uint8_t *)(self + 0x3c4) = 0;
            ReleaseRef_45a0b0((uint8_t *)f.str[1]);
            return;
        }
        if (r != 1) {
            do {
                uint32_t addlen = StrLen_45a0b0((const uint8_t *)&f.ch);
                uint32_t cap = GAME_VAR(uint32_t, 0x5da354);

                if (cap - f.str[2] <= addlen) {
                    CALL_CDECL(0x5c1ad6);
                }

                if (addlen != 0) {
                    uint32_t newlen = f.str[2] + addlen;
                    if ((uint8_t)CALL_THIS(0x402980, f.str, newlen, 0) != 0) {
                        CopyBytes_45a0b0((uint8_t *)f.str[1] + f.str[2], (const uint8_t *)&f.ch, addlen);
                        f.str[2] = newlen;
                        ((uint8_t *)f.str[1])[newlen] = 0;
                    }
                }

                if (f.ch == 0x20 || f.ch == 0x2d) {
                    if (f.in_word != 0) {
                        break;
                    }
                } else {
                    f.in_word = 1;
                    if (**(uint8_t **)(self + 0xe4) == 0x3c) {
                        break;
                    }
                }
            } while (CALL_THIS(0x45a610, self, &f.ch) == 0);

            uint32_t slot = *(uint32_t *)(self + 0x3c8);
            uint32_t vtbl = *(uint32_t *)self;
            uint32_t arg3 = *(uint32_t *)(slot + 4);
            CALL_THIS(*(uint32_t *)(vtbl + 0x2c), self, self + 0x7c, f.str, arg3);

            uint32_t next = *(uint32_t *)(self + 0x3c8);
            count--;
            uint8_t *ptr = (uint8_t *)f.str[1];
            *(uint32_t *)(self + 0x3c8) = next + 8;
            ReleaseRef_45a0b0(ptr);
        } else {
            ReleaseRef_45a0b0((uint8_t *)f.str[1]);
        }

        f.str[1] = 0;
        f.str[2] = 0;
        f.str[3] = 0;
        if (count == 0) {
            return;
        }
    }
}
