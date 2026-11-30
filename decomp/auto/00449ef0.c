#include "../decomp.h"

/* Serialize (mode!=0) or deserialize (mode==0) a record of 16-bit arrays with count fields, byte-swapped via 0x4022e0/0x402460 */
static void Xfer2_449ef0(uint8_t *s, uint8_t *dst) {
    int i;
    if (FIELD(uint8_t, s, 0x14) != 0) {
        for (i = 0; i < 2; i++) {
            CALL_THIS(0x44b690, s + 4, FIELD(uint32_t, s, 0xc), dst + i);
        }
    } else {
        i = 0;
        do {
            uint32_t idx = FIELD(uint32_t, s, 0x18);
            i++;
            FIELD(uint32_t, s, 0x18) = idx + 1;
            dst[i - 1] = FIELD(uint8_t *, s, 8)[idx];
        } while (i < 2);
    }
}

static void Zero16_449ef0(uint8_t *base, int from, int total) {
    int i;
    for (i = from; i < total; i++) {
        FIELD(uint16_t, base, i * 2) = 0;
    }
}

GAME_FN(0x449ef0, CDECLCALL, uint32_t, Stream_SerializeRecord_449ef0, (uint8_t *s, uint8_t *p)) {
    uint32_t buf = (uint32_t)s;
    uint32_t cnt;
    int i;

    if (FIELD(uint8_t, s, 0x14) != 0) {
        CALL_THIS(0x44b580, s, p + 0xdc);
        cnt = FIELD(uint16_t, p, 0xdc);
        if (cnt > 0x50) cnt = 0x50;
        FIELD(uint16_t, p, 0xdc) = (uint16_t)cnt;
        if ((uint16_t)cnt != 0) {
            i = 0;
            do {
                buf = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, p, i * 2));
                CALL_THIS(0x44b580, s, &buf);
                i++;
            } while (i < (int)FIELD(uint16_t, p, 0xdc));
        }

        CALL_THIS(0x44b580, s, p + 0xe0);
        cnt = FIELD(uint16_t, p, 0xe0);
        if (cnt > 0xf) cnt = 0xf;
        FIELD(uint16_t, p, 0xe0) = (uint16_t)cnt;
        if ((uint16_t)cnt != 0) {
            i = 0;
            do {
                buf = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, p, 0xbe + i * 2));
                CALL_THIS(0x44b580, s, &buf);
                i++;
            } while (i < (int)FIELD(uint16_t, p, 0xe0));
        }

        Xfer2_449ef0(s, p + 0xde);
        cnt = FIELD(uint16_t, p, 0xde);
        if (cnt > 0xf) cnt = 0xf;
        FIELD(uint16_t, p, 0xde) = (uint16_t)cnt;
        if ((uint16_t)cnt == 0) return (uint32_t)s;
        i = 0;
        do {
            buf = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, p, 0xa0 + i * 2));
            Xfer2_449ef0(s, (uint8_t *)&buf);
            i++;
        } while (i < (int)FIELD(uint16_t, p, 0xde));
        return (uint32_t)s;
    }

    Xfer2_449ef0(s, p + 0xdc);
    cnt = FIELD(uint16_t, p, 0xdc);
    if (cnt > 0x50) cnt = 0x50;
    FIELD(uint16_t, p, 0xdc) = (uint16_t)cnt;
    i = 0;
    if ((uint16_t)cnt != 0) {
        do {
            Xfer2_449ef0(s, (uint8_t *)&buf);
            FIELD(uint16_t, p, i * 2) = (uint16_t)CALL_CDECL(0x402460, buf);
            i++;
        } while (i < (int)FIELD(uint16_t, p, 0xdc));
    }
    if (i < 0x50) Zero16_449ef0(p, i, 0x50);

    Xfer2_449ef0(s, p + 0xe0);
    cnt = FIELD(uint16_t, p, 0xe0);
    if (cnt > 0xf) cnt = 0xf;
    FIELD(uint16_t, p, 0xe0) = (uint16_t)cnt;
    i = 0;
    if ((uint16_t)cnt != 0) {
        do {
            Xfer2_449ef0(s, (uint8_t *)&buf);
            FIELD(uint16_t, p, 0xbe + i * 2) = (uint16_t)CALL_CDECL(0x402460, buf);
            i++;
        } while (i < (int)FIELD(uint16_t, p, 0xe0));
    }
    if (i < 0xf) Zero16_449ef0(p + 0xbe, i, 0xf);

    Xfer2_449ef0(s, p + 0xde);
    cnt = FIELD(uint16_t, p, 0xde);
    if (cnt > 0xf) cnt = 0xf;
    FIELD(uint16_t, p, 0xde) = (uint16_t)cnt;
    i = 0;
    if ((uint16_t)cnt != 0) {
        do {
            Xfer2_449ef0(s, (uint8_t *)&buf);
            FIELD(uint16_t, p, 0xa0 + i * 2) = (uint16_t)CALL_CDECL(0x402460, buf);
            i++;
        } while (i < (int)FIELD(uint16_t, p, 0xde));
    }
    if (i < 0xf) Zero16_449ef0(p + 0xa0, i, 0xf);
    return (uint32_t)s;
}
