#include "../decomp.h"

typedef struct Str_44e900 {
    uint32_t pad;   /* 0x00 */
    char *ptr;      /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t res;   /* 0x0c */
} Str_44e900;
_Static_assert(offsetof(Str_44e900, ptr) == 4 && offsetof(Str_44e900, len) == 8, "Str_44e900");

static uint32_t strlen_44e900(const char *s) {
    uint32_t n = 0;
    while (s[n]) n++;
    return n;
}

static char *StrAt_44e900(Str_44e900 *s, uint32_t i) {
    if (s->len < i || s->ptr == 0) return (char *)ADDR(String_Empty);
    CALL(sub_44ee30, s);
    return s->ptr + i;
}

/* text-input widget per-frame key handling (cursor movement, filename-safe text insertion) */
GAME_FN(0x44e900, THISCALL, void, sub_44e900, (uint8_t *self)) {
    uint32_t keys = (uint32_t)(self + 0x11c);
    Str_44e900 A, B;
    if (FIELD(uint8_t, self, 0x14) == 0) return;

    if ((uint8_t)CALL(Keys_IsPressed, keys, 4) ||
        (FIELD(uint32_t, self, 0xb18) > 0x10 && (uint8_t)CALL(Keys_IsHeld, keys, 4))) {
        int32_t size;
        int32_t next;
        if (FIELD(int32_t, self, 0x34) == 0) size = 0;
        else size = (FIELD(int32_t, self, 0x38) - FIELD(int32_t, self, 0x34)) >> 2;
        next = FIELD(int32_t, self, 0x28) + 1;
        if (next < size - 1) {
            FIELD(uint32_t, self, 0x2c) = 0;
            FIELD(int32_t, self, 0x28) = next;
        } else if (FIELD(int32_t, self, 0x34) == 0) {
            FIELD(uint32_t, self, 0x2c) = 0;
            FIELD(int32_t, self, 0x28) = -1;
        } else {
            FIELD(uint32_t, self, 0x2c) = 0;
            FIELD(int32_t, self, 0x28) = ((FIELD(int32_t, self, 0x38) - FIELD(int32_t, self, 0x34)) >> 2) - 1;
        }
    }

    if ((uint8_t)CALL(Keys_IsPressed, keys, 3) ||
        (FIELD(uint32_t, self, 0xb18) > 0x10 && (uint8_t)CALL(Keys_IsHeld, keys, 3))) {
        int32_t v = FIELD(int32_t, self, 0x28) - 1;
        FIELD(uint32_t, self, 0x2c) = 0;
        FIELD(int32_t, self, 0x28) = (v <= 0) ? 0 : v;
    }

    if ((uint8_t)CALL(Keys_IsPressed, keys, 0xb)) {
        FIELD(uint32_t, self, 0x28) = 0;
        FIELD(uint32_t, self, 0x2c) = 0;
    }

    if ((uint8_t)CALL(Keys_IsPressed, keys, 0xc)) {
        int32_t size;
        if (FIELD(int32_t, self, 0x34) == 0) size = 0;
        else size = (FIELD(int32_t, self, 0x38) - FIELD(int32_t, self, 0x34)) >> 2;
        FIELD(uint32_t, self, 0x2c) = 0;
        FIELD(int32_t, self, 0x28) = size - 1;
    }

    if (FIELD(int32_t, GAME_VAR(uint32_t, 0x5f33c0), 0x11c) == 2 && FIELD(uint32_t, self, 0x20) < 0x14) {
        uint32_t i;
        CALL(RefString_Release, &A, 0);
        if (FIELD(int32_t, GAME_VAR(uint32_t, 0x5f33c0), 0x11c) == 2) {
            uint32_t src = GAME_VAR(uint32_t, 0x5f33c0) + 0x114;
            CALL(String_AssignN, &A, src, strlen_44e900((const char *)src));
            CALL(String_AppendN, &A, 0x5f3298, strlen_44e900((const char *)0x5f3298));
        } else {
            uint32_t n = strlen_44e900((const char *)0x5f3298);
            if ((uint8_t)CALL(StrBuf_Reserve, &A, n, 1)) {
                uint32_t k;
                char *d = A.ptr;
                const char *s = (const char *)0x5f3298;
                for (k = 0; k < n; k++) d[k] = s[k];
                CALL(sub_402960, &A, n);
            }
        }
        if (A.ptr != 0) CALL(sub_44ee30, &A);
        CALL(RefString_Release, &B, 0);
        i = 0;
        for (;;) {
            char c;
            if (*StrAt_44e900(&A, i) == 0) break;
            c = *StrAt_44e900(&A, i);
            switch (c) {
            case 0x20: case 0x22: case 0x2a: case 0x2f: case 0x3a:
            case 0x3c: case 0x3e: case 0x3f: case 0x5c: case 0x7c:
                goto done;
            default:
                break;
            }
            {
                uint8_t ch = (uint8_t)*StrAt_44e900(&A, i);
                CALL(String_InsertChar, self, (uint32_t)ch, FIELD(uint32_t, self, 0x28));
            }
            i++;
            FIELD(uint32_t, self, 0x2c) = 0;
        }
done:
        CALL(RefString_Release, &B, 1);
        CALL(RefString_Release, &A, 1);
    }

    if ((uint8_t)CALL(Keys_IsPressed, keys, 0xa) ||
        (FIELD(uint32_t, self, 0xb18) > 0x10 && (uint8_t)CALL(Keys_IsHeld, keys, 0xa))) {
        CALL(String_EraseOne, self, FIELD(uint32_t, self, 0x28));
        FIELD(uint32_t, self, 0x2c) = 0;
    }

    if ((uint8_t)CALL(Keys_IsPressed, keys, 9) ||
        (FIELD(uint32_t, self, 0xb18) > 0x10 && (uint8_t)CALL(Keys_IsHeld, keys, 9))) {
        int32_t cur = FIELD(int32_t, self, 0x28);
        if (cur != 0) {
            int32_t v;
            CALL(String_EraseOne, self, (uint32_t)(cur - 1));
            v = FIELD(int32_t, self, 0x28) - 1;
            FIELD(uint32_t, self, 0x2c) = 0;
            FIELD(int32_t, self, 0x28) = (v <= 0) ? 0 : v;
        }
    }
}
