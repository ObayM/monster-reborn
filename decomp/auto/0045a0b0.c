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
    uint8_t *sp = (uint8_t *)guest_frame();

    if (*(uint8_t *)(self + 0x3c4) == 0) {
        return;
    }
    if (*(uint32_t *)(sp + 0x38) == 0) {
        return;
    }

    for (;;) {
        uint32_t slen;

        *(uint8_t *)(sp + 0x18) = *(uint8_t *)(sp + 0x38);
        *(uint32_t *)(sp + 0x1c) = 0;
        slen = StrLen_45a0b0((const uint8_t *)0x5f23d4);
        *(uint32_t *)(sp + 0x20) = 0;
        *(uint32_t *)(sp + 0x24) = 0;
        CALL_THIS(0x412b10, (uint32_t)(sp + 0x18), 0x5f23d4u, slen);

        *(uint32_t *)(sp + 0x14) = 0;
        *(uint8_t *)(sp + 0x13) = 0;
        {
            uint32_t r = CALL_THIS(0x45a610, (uint32_t)self, (uint32_t)(sp + 0x14));

            if (r == 2) {
                uint8_t *ptr;
                *(uint8_t *)(self + 0x3c4) = 0;
                ptr = *(uint8_t **)(sp + 0x1c);
                ReleaseRef_45a0b0(ptr);
                return;
            }
            if (r == 1) {
                uint8_t *ptr = *(uint8_t **)(sp + 0x1c);
                ReleaseRef_45a0b0(ptr);
                goto reset_and_next;
            }
        }

    process_char:
        {
            uint32_t addlen = StrLen_45a0b0(sp + 0x14);
            uint32_t cap = GAME_VAR(uint32_t, 0x5da354);
            uint32_t curlen = *(uint32_t *)(sp + 0x20);

            if ((uint32_t)(cap - curlen) <= addlen) {
                CALL_CDECL(0x5c1ad6);
            }

            if (addlen != 0) {
                uint32_t base_len = *(uint32_t *)(sp + 0x20);
                uint32_t newlen = base_len + addlen;
                uint32_t rv = CALL_THIS(0x402980, (uint32_t)(sp + 0x18), newlen, 0);

                if ((rv & 0xff) != 0) {
                    uint8_t *ptr = *(uint8_t **)(sp + 0x1c);
                    uint32_t len2 = *(uint32_t *)(sp + 0x20);
                    CopyBytes_45a0b0(ptr + len2, sp + 0x14, addlen);
                    ptr = *(uint8_t **)(sp + 0x1c);
                    *(uint32_t *)(sp + 0x20) = newlen;
                    ptr[newlen] = 0;
                }
            }
        }

        {
            uint32_t ch = *(uint32_t *)(sp + 0x14);

            if (ch == 0x20 || ch == 0x2d) {
                if (*(uint8_t *)(sp + 0x13) == 0) {
                    goto read_next;
                }
                goto break_sequence;
            }

            *(uint8_t *)(sp + 0x13) = 1;
            {
                uint8_t *st = *(uint8_t **)(self + 0xe4);
                if (*st == 0x3c) {
                    goto break_sequence;
                }
            }
        }

    read_next:
        {
            uint32_t r = CALL_THIS(0x45a610, (uint32_t)self, (uint32_t)(sp + 0x14));
            if (r == 0) {
                goto process_char;
            }
        }

    break_sequence:
        {
            uint32_t slot = *(uint32_t *)(self + 0x3c8);
            uint32_t vtbl = *(uint32_t *)self;
            uint32_t arg3 = *(uint32_t *)(slot + 4);
            uint32_t target = *(uint32_t *)(vtbl + 0x2c);

            CALL_THIS(target, (uint32_t)self, (uint32_t)(self + 0x7c),
                      (uint32_t)(sp + 0x18), arg3);
        }

        {
            uint32_t nextslot = *(uint32_t *)(self + 0x3c8);
            uint32_t c = *(uint32_t *)(sp + 0x38);
            uint8_t *ptr;

            c = c - 1;
            *(uint32_t *)(sp + 0x38) = c;
            ptr = *(uint8_t **)(sp + 0x1c);
            *(uint32_t *)(self + 0x3c8) = nextslot + 8;
            ReleaseRef_45a0b0(ptr);
        }

    reset_and_next:
        {
            uint32_t c = *(uint32_t *)(sp + 0x38);
            *(uint32_t *)(sp + 0x1c) = 0;
            *(uint32_t *)(sp + 0x20) = 0;
            *(uint32_t *)(sp + 0x24) = 0;
            if (c == 0) {
                return;
            }
        }
    }
}
