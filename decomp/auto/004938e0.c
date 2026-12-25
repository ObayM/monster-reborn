#include "../decomp.h"

static uint32_t StrLen_4938e0(const char *s)
{
    uint32_t n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

static void CopyBytes_4938e0(uint8_t *dst, const uint8_t *src, uint32_t n)
{
    uint32_t i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

static void AssignLiteral_4938e0(uint8_t *obj, const char *lit)
{
    uint32_t n = StrLen_4938e0(lit);
    uint32_t raw;
    uint8_t *ptr;
    uint8_t ref;

    if (n > 0xfffffffdU) {
        CALL(Xlen_5c1ad6);
    }

    raw = FIELD(uint32_t, obj, 0x04);
    ptr = (uint8_t *)raw;
    if (ptr != 0) {
        ref = ptr[-1];
        if (ref != 0 && ref != 0xff) {
            if (n != 0) {
                goto alloc_copy;
            }
            ptr[-1] = (uint8_t)(ref - 1);
            CALL(RefString_Release, obj, (uint32_t)0);
            return;
        }
    }

    if (n == 0) {
        CALL(RefString_Release, obj, (uint32_t)1);
        return;
    }

    raw = FIELD(uint32_t, obj, 0x0c);
    if (raw > 0x1fU || raw < n) {
        CALL(RefString_Release, obj, (uint32_t)1);
        goto alloc_copy;
    }
    goto copy_direct;

alloc_copy:
    CALL(String_Copy, obj, n);

copy_direct:
    ptr = (uint8_t *)FIELD(uint32_t, obj, 0x04);
    CopyBytes_4938e0(ptr, (const uint8_t *)lit, n);
    FIELD(uint32_t, obj, 0x08) = n;
    ptr = (uint8_t *)FIELD(uint32_t, obj, 0x04);
    ptr[n] = 0;
}

/* initializes caption/classname strings and fixed dimensions of a configuration object */
GAME_FN(0x4938e0, STDCALL, uint32_t, Config_Init, (uint8_t *obj))
{
    AssignLiteral_4938e0(obj, (const char *)STR(0x5ec954, "CAPTION"));
    AssignLiteral_4938e0(obj + 0x10, (const char *)STR(0x5ec948, "CLASSNAME"));
    FIELD(uint32_t, obj, 0x20) = 0x280;
    FIELD(uint32_t, obj, 0x24) = 0x1e0;
    FIELD(uint32_t, obj, 0x28) = 0xca0000;
    return 0;
}
