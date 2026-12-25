#include "../decomp.h"

/* copies the string embedded at this+0x14 into dest, capped at a global maximum length */
GAME_FN(0x543630, THISCALL, uint8_t *, GameFile_GetPath, (uint8_t *self, uint8_t *dest)) {
    uint8_t kind = *(uint8_t *)(self + 0x14);
    uint8_t *source = self + 0x14;
    uint32_t srcLen;
    uint32_t maxLen;
    uint32_t n;

    *(uint8_t *)dest = kind;
    FIELD(uint32_t, dest, 0x04) = 0;
    FIELD(uint32_t, dest, 0x08) = 0;
    FIELD(uint32_t, dest, 0x0c) = 0;

    srcLen = FIELD(uint32_t, self, 0x1c);
    maxLen = String_NoPosition;
    n = srcLen;
    if (maxLen < n)
        n = maxLen;

    if (dest == source) {
        uint32_t savedMax = maxLen;
        uint32_t rem;
        uint32_t clip;

        if (n != 0)
            CALL(String_ThrowOutOfRange);

        CALL(Str_Unshare, dest);

        rem = FIELD(uint32_t, dest, 0x08) - n;
        clip = savedMax;
        if (rem < clip)
            clip = rem;

        if (clip != 0) {
            uint32_t data = FIELD(uint32_t, dest, 0x04);
            uint32_t count = rem - clip;
            uint32_t dst = n + data;
            uint32_t src = dst + clip;

            CALL(Mem_MoveBytes, (uint8_t *)dst, (uint8_t *)src, count);

            data = FIELD(uint32_t, dest, 0x08) - clip;
            if ((uint8_t)CALL(String_Reserve, dest, data, 0)) {
                CALL(String_SetLength, dest, data);
            }
        }

        CALL(Str_Unshare, dest);
        return dest;
    }

    if (n != 0 && n == srcLen) {
        uint8_t *p = (uint8_t *)FIELD(uint32_t, self, 0x18);
        if (p == 0)
            p = (uint8_t *)ADDR(String_Empty);

        if (*(uint8_t *)(p - 1) < 0xfe) {
            uint8_t rc;

            CALL(String_Tidy, dest, 1);

            p = (uint8_t *)FIELD(uint32_t, self, 0x18);
            if (p == 0)
                p = (uint8_t *)ADDR(String_Empty);

            FIELD(uint32_t, dest, 0x04) = (uint32_t)p;
            FIELD(uint32_t, dest, 0x08) = FIELD(uint32_t, self, 0x1c);
            FIELD(uint32_t, dest, 0x0c) = FIELD(uint32_t, self, 0x20);

            rc = *(uint8_t *)(p - 1);
            *(uint8_t *)(p - 1) = (uint8_t)(rc + 1);
            return dest;
        }
    }

    if ((uint8_t)CALL(String_Reserve, dest, n, 1)) {
        uint8_t *p = (uint8_t *)FIELD(uint32_t, self, 0x18);
        uint8_t *dp;
        uint32_t i;

        if (p == 0)
            p = (uint8_t *)ADDR(String_Empty);

        dp = (uint8_t *)FIELD(uint32_t, dest, 0x04);
        for (i = 0; i < n; i++)
            dp[i] = p[i];

        dp = (uint8_t *)FIELD(uint32_t, dest, 0x04);
        FIELD(uint32_t, dest, 0x08) = n;
        dp[n] = 0;
    }

    return dest;
}
