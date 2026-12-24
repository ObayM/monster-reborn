#include "../decomp.h"

/* Assigns a string to a reference-counted string member and checks the adjusted object. */
GAME_FN(0x490a20, THISCALL, uint32_t, RefString_Assign_490a20,
        (uint8_t *self, const char *str, uint32_t flag)) {
    uint32_t base = (uint32_t)self - *(uint32_t *)(self - 4);

    uint32_t p1 = *(uint32_t *)((uint8_t *)base - 0x5c);
    uint32_t p2 = *(uint32_t *)((uint8_t *)p1 + 4);
    uint32_t obj = p2 + base - 0x5c;
    uint32_t vtbl = *(uint32_t *)((uint8_t *)obj);
    uint32_t fn = *(uint32_t *)((uint8_t *)vtbl + 0x30);
    CALL_THIS(fn, (uint8_t *)obj);

    *(uint8_t *)((uint8_t *)base - 0x57) = (uint8_t)flag;

    uint32_t len = 0;
    volatile const uint8_t *scan = (volatile const uint8_t *)str;
    while (scan[len] != 0) {
        len++;
    }
    if (len > 0xfffffffdU) {
        CALL_CDECL(0x5c1ad6);
    }

    uint8_t *strObj = (uint8_t *)(base - 0x38U);
    uint32_t buf = *(uint32_t *)((uint8_t *)base - 0x34U);
    if (buf != 0) {
        uint8_t ref = *(uint8_t *)(buf - 1U);
        if (ref != 0 && ref != 0xff) {
            if (len == 0) {
                *(uint8_t *)(buf - 1U) = (uint8_t)(ref - 1);
                *(uint32_t *)((uint8_t *)base - 0x34U) = 0;
                *(uint32_t *)((uint8_t *)base - 0x30U) = 0;
                *(uint32_t *)((uint8_t *)base - 0x2cU) = 0;
                goto done;
            }
            goto string_copy;
        }
    }

    if (len == 0) {
        CALL_THIS(0x402850, strObj, 1);
        goto done;
    }

    {
        uint32_t cap = *(uint32_t *)((uint8_t *)base - 0x2cU);
        if (cap > 0x1fU || cap < len) {
            CALL_THIS(0x402850, strObj, 1);
            goto string_copy;
        }
        goto manual_copy;
    }

string_copy:
    CALL_THIS(0x402aa0, strObj, len);

manual_copy:
    {
        uint32_t dst = *(uint32_t *)((uint8_t *)base - 0x34U);
        const uint8_t *src = (const uint8_t *)str;
        uint32_t dwords = len >> 2;
        uint32_t bytes = len & 3U;

        volatile uint32_t *d32 = (volatile uint32_t *)dst;
        volatile const uint32_t *s32 = (volatile const uint32_t *)src;
        while (dwords != 0) {
            *d32 = *s32;
            d32++;
            s32++;
            dwords--;
        }

        volatile uint8_t *d8 = (volatile uint8_t *)d32;
        volatile const uint8_t *s8 = (volatile const uint8_t *)s32;
        while (bytes != 0) {
            *d8 = *s8;
            d8++;
            s8++;
            bytes--;
        }

        uint32_t dest_after = *(uint32_t *)((uint8_t *)base - 0x34U);
        *(uint32_t *)((uint8_t *)base - 0x30U) = len;
        *(uint8_t *)(dest_after + len) = 0;
    }

done:
    {
        uint32_t result = CALL_THIS(0x48ffe0, (uint8_t *)(base - 0x6cU));
        if (result != 0) {
            *(uint8_t *)((uint8_t *)base - 0x56U) = 0;
            return result & 0xffffff00U;
        }
        return 1;
    }
}
