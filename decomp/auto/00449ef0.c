#include "../decomp.h"

static void RawRead2_449ef0(uint8_t *s, uint8_t *dst) {
    uint32_t i;
    for (i = 0; i < 2; i++) {
        uint32_t idx = FIELD(uint32_t, s, 0x18);
        uint8_t *buf;
        FIELD(uint32_t, s, 0x18) = idx + 1;
        buf = FIELD(uint8_t *, s, 0x8);
        dst[i] = buf[idx];
    }
}

static void Xfer2_449ef0(uint8_t *s, uint8_t *dst) {
    uint32_t i;
    if (FIELD(uint8_t, s, 0x14) != 0) {
        for (i = 0; i < 2; i++) {
            CALL_THIS(0x44b690, s + 4, FIELD(uint32_t, s, 0xc), dst + i);
        }
    } else {
        RawRead2_449ef0(s, dst);
    }
}

static void ZeroTail_449ef0(uint8_t *base, uint32_t from, uint32_t total) {
    uint32_t words = total - from;
    uint8_t *q = base + from * 2;
    uint32_t dwords = words >> 1;
    while (dwords != 0) {
        FIELD(uint32_t, q, 0) = 0;
        q += 4;
        dwords--;
    }
    if ((words & 1) != 0) {
        FIELD(uint16_t, q, 0) = 0;
    }
}

/* Transfer a record with three 16-bit card arrays (lengths 0x50, 0xf, 0xf) to/from a stream */
GAME_FN(0x449ef0, CDECLCALL, uint32_t, Stream_XferRecord_449ef0, (uint8_t *s, uint8_t *p)) {
    uint8_t *f = (uint8_t *)guest_frame();
    uint32_t i, cnt, ret;

    if (FIELD(uint8_t, s, 0x14) != 0) {
        /* serialize branch */
        CALL_THIS(0x44b580, s, p + 0xdc);
        cnt = FIELD(uint16_t, p, 0xdc);
        if (cnt > 0x50u) cnt = 0x50u;
        FIELD(uint16_t, p, 0xdc) = (uint16_t)cnt;
        if (cnt != 0) {
            uint8_t *src = p;
            uint32_t k = 0;
            do {
                ret = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, src, 0));
                FIELD(uint32_t, f, 0x18) = ret;
                CALL_THIS(0x44b580, s, f + 0x18);
                src += 2;
                k++;
                cnt = FIELD(uint16_t, p, 0xdc);
            } while ((int32_t)k < (int32_t)cnt);
        }

        CALL_THIS(0x44b580, s, p + 0xe0);
        cnt = FIELD(uint16_t, p, 0xe0);
        if (cnt > 0xfu) cnt = 0xfu;
        FIELD(uint16_t, p, 0xe0) = (uint16_t)cnt;
        if (cnt != 0) {
            uint8_t *src = p + 0xbe;
            uint32_t k = 0;
            do {
                ret = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, src, 0));
                FIELD(uint32_t, f, 0x18) = ret;
                CALL_THIS(0x44b580, s, f + 0x18);
                src += 2;
                k++;
                cnt = FIELD(uint16_t, p, 0xe0);
            } while ((int32_t)k < (int32_t)cnt);
        }

        Xfer2_449ef0(s, p + 0xde);
        cnt = FIELD(uint16_t, p, 0xde);
        if (cnt > 0xfu) cnt = 0xfu;
        FIELD(uint16_t, p, 0xde) = (uint16_t)cnt;
        FIELD(uint32_t, f, 0x1c) = 0;
        if (cnt != 0) {
            uint8_t *q = p + 0xa0;
            FIELD(uint32_t, f, 0x10) = (uint32_t)q;
            do {
                ret = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, q, 0));
                FIELD(uint32_t, f, 0x18) = ret;
                Xfer2_449ef0(s, f + 0x18);
                q += 2;
                FIELD(uint32_t, f, 0x10) = (uint32_t)q;
                i = FIELD(uint32_t, f, 0x1c) + 1;
                FIELD(uint32_t, f, 0x1c) = i;
                cnt = FIELD(uint16_t, p, 0xde);
            } while ((int32_t)i < (int32_t)cnt);
        }
        return (uint32_t)s;
    }

    /* deserialize branch */
    RawRead2_449ef0(s, p + 0xdc);
    cnt = FIELD(uint16_t, p, 0xdc);
    if (cnt > 0x50u) cnt = 0x50u;
    FIELD(uint16_t, p, 0xdc) = (uint16_t)cnt;
    FIELD(uint32_t, f, 0x1c) = 0;
    i = 0;
    if (cnt != 0) {
        uint8_t *q = p;
        FIELD(uint32_t, f, 0x10) = (uint32_t)q;
        do {
            Xfer2_449ef0(s, f + 0x18);
            ret = CALL_CDECL(0x402460, FIELD(uint32_t, f, 0x18));
            FIELD(uint16_t, q, 0) = (uint16_t)ret;
            q += 2;
            FIELD(uint32_t, f, 0x10) = (uint32_t)q;
            i = FIELD(uint32_t, f, 0x1c) + 1;
            FIELD(uint32_t, f, 0x1c) = i;
            cnt = FIELD(uint16_t, p, 0xdc);
        } while ((int32_t)i < (int32_t)cnt);
    }
    if ((int32_t)i < 0x50) ZeroTail_449ef0(p, i, 0x50u);

    Xfer2_449ef0(s, p + 0xe0);
    cnt = FIELD(uint16_t, p, 0xe0);
    if (cnt > 0xfu) cnt = 0xfu;
    FIELD(uint16_t, p, 0xe0) = (uint16_t)cnt;
    FIELD(uint32_t, f, 0x1c) = 0;
    i = 0;
    if (cnt != 0) {
        uint8_t *q = p + 0xbe;
        FIELD(uint32_t, f, 0x10) = (uint32_t)q;
        do {
            Xfer2_449ef0(s, f + 0x18);
            ret = CALL_CDECL(0x402460, FIELD(uint32_t, f, 0x18));
            FIELD(uint16_t, q, 0) = (uint16_t)ret;
            q += 2;
            FIELD(uint32_t, f, 0x10) = (uint32_t)q;
            i = FIELD(uint32_t, f, 0x1c) + 1;
            FIELD(uint32_t, f, 0x1c) = i;
            cnt = FIELD(uint16_t, p, 0xe0);
        } while ((int32_t)i < (int32_t)cnt);
    }
    if ((int32_t)i < 0xf) ZeroTail_449ef0(p + 0xbe, i, 0xfu);

    Xfer2_449ef0(s, p + 0xde);
    cnt = FIELD(uint16_t, p, 0xde);
    if (cnt > 0xfu) cnt = 0xfu;
    FIELD(uint16_t, p, 0xde) = (uint16_t)cnt;
    FIELD(uint32_t, f, 0x1c) = 0;
    i = 0;
    if (cnt != 0) {
        uint8_t *q = p + 0xa0;
        FIELD(uint32_t, f, 0x10) = (uint32_t)q;
        do {
            Xfer2_449ef0(s, f + 0x18);
            ret = CALL_CDECL(0x402460, FIELD(uint32_t, f, 0x18));
            FIELD(uint16_t, q, 0) = (uint16_t)ret;
            q += 2;
            FIELD(uint32_t, f, 0x10) = (uint32_t)q;
            i = FIELD(uint32_t, f, 0x1c) + 1;
            FIELD(uint32_t, f, 0x1c) = i;
            cnt = FIELD(uint16_t, p, 0xde);
        } while ((int32_t)i < (int32_t)cnt);
    }
    if ((int32_t)i < 0xf) ZeroTail_449ef0(p + 0xa0, i, 0xfu);

    return (uint32_t)s;
}
