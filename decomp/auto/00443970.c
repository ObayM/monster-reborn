#include "../decomp.h"

/* copies a 16-byte string entry from an indexed slot in a table */
GAME_FN(0x443970, THISCALL, uint32_t, StrEntry_CopyFromSlot_443970, (uint32_t self, uint32_t dst, uint32_t idx)) {
    uint32_t src = self + ((idx + 5u) << 4);
    uint8_t kind = *(volatile uint8_t *)(src);

    *(volatile uint32_t *)(dst + 4) = 0;
    *(volatile uint8_t *)(dst) = kind;
    *(volatile uint32_t *)(dst + 8) = 0;
    *(volatile uint32_t *)(dst + 0xc) = 0;

    uint32_t srcLen = *(volatile uint32_t *)(src + 8);
    uint32_t global = GAME_VAR(uint32_t, 0x5da354);
    uint32_t len = srcLen;
    if (global < len) len = global;

    if (dst == src) {
        uint32_t limit = global;
        if (len > 0) {
            CALL_CDECL(0x5c1d02);
        }
        CALL_THIS(0x404230, dst);

        uint32_t rem = *(volatile uint32_t *)(dst + 8);
        rem -= len;
        if (rem < limit) limit = rem;

        if (limit > 0) {
            uint32_t count = rem - limit;
            uint32_t buf = *(volatile uint32_t *)(dst + 4);
            uint32_t base = len + buf;
            CALL_CDECL(0x5c38c0, base, base + limit, count);

            uint32_t newLen = *(volatile uint32_t *)(dst + 8);
            newLen -= limit;
            uint32_t ok = CALL_THIS(0x402980, dst, newLen, 0);
            if (ok & 0xffu) {
                CALL_THIS(0x402960, dst, newLen);
            }
        }

        CALL_THIS(0x404230, dst);
        return dst;
    }

    if (len > 0 && len == srcLen) {
        uint32_t buf = *(volatile uint32_t *)(src + 4);
        if (buf == 0) buf = 0x5da40cu;

        if (*(volatile uint8_t *)(buf - 1) < 0xfeu) {
            CALL_THIS(0x402850, dst, 1);

            uint32_t buf2 = *(volatile uint32_t *)(src + 4);
            if (buf2 == 0) buf2 = 0x5da40cu;

            *(volatile uint32_t *)(dst + 4) = buf2;
            *(volatile uint32_t *)(dst + 8) = *(volatile uint32_t *)(src + 8);
            *(volatile uint32_t *)(dst + 0xc) = *(volatile uint32_t *)(src + 0xc);

            uint8_t ref = *(volatile uint8_t *)(buf2 - 1);
            ref = (uint8_t)(ref + 1u);
            *(volatile uint8_t *)(buf2 - 1) = ref;
            return dst;
        }
    }

    uint32_t ok = CALL_THIS(0x402980, dst, len, 1);
    if (ok & 0xffu) {
        uint32_t srcBuf = *(volatile uint32_t *)(src + 4);
        if (srcBuf == 0) srcBuf = 0x5da40cu;
        uint32_t dstBuf = *(volatile uint32_t *)(dst + 4);

        uint32_t n = len;
        uint32_t dwords = n >> 2;
        while (dwords != 0) {
            *(volatile uint32_t *)(dstBuf) = *(volatile uint32_t *)(srcBuf);
            dstBuf += 4;
            srcBuf += 4;
            dwords--;
        }

        uint32_t bytes = n & 3u;
        while (bytes != 0) {
            *(volatile uint8_t *)(dstBuf) = *(volatile uint8_t *)(srcBuf);
            dstBuf++;
            srcBuf++;
            bytes--;
        }

        uint32_t finalBuf = *(volatile uint32_t *)(dst + 4);
        *(volatile uint32_t *)(dst + 8) = len;
        *(volatile uint8_t *)(finalBuf + len) = 0;
    }

    return dst;
}
