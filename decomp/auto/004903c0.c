#include "../decomp.h"

/* state update: synchronizes a work object, adjusts position, and invokes completion callbacks */
GAME_FN(0x4903c0, THISCALL, void, sub_4903c0, (uint8_t *self)) {
    uint32_t p30, arg18, ebp_val, edi_val, i6, v, shift;
    uint32_t p54, p50, vtable, got, got2, sum;
    uint32_t p10, base, qaddr, vtq;
    int32_t diff;
    uint8_t cond;

    if (FIELD(uint8_t, self, 0x16) == 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1c4), FIELD(uint32_t, self, 0x1c));
        return;
    }

    if (FIELD(uint8_t, self, 0x17) == 0) {
        if (CALL_THIS(0x4901e0, self) != 0) {
            arg18 = FIELD(uint32_t, self, 0x1c);
            FIELD(uint8_t, self, 0x16) = 0;
            CALL_STD(GAME_VAR(uint32_t, 0x5da1c4), arg18);
            return;
        }

        p30 = FIELD(uint32_t, self, 0x30);
        arg18 = FIELD(uint32_t, self, 0x18);
        vtable = *(uint32_t *)p30;
        ebp_val = CALL_THIS(*(uint32_t *)(vtable + 0x2c), (void *)p30, arg18);

        p54 = FIELD(uint32_t, self, 0x54);
        if (p54 != 0) {
            p50 = FIELD(uint32_t, self, 0x50);
            if (p50 != 0) {
                vtable = *(uint32_t *)p54;
                CALL_STD(*(uint32_t *)(vtable + 0x34), (void *)p54, 0);

                p50 = FIELD(uint32_t, self, 0x50);
                FIELD(uint32_t, self, 0x58) = 0;
                vtable = *(uint32_t *)p50;
                v = CALL_THIS(*(uint32_t *)(vtable + 0x18), (void *)p50);

                shift = v >> 3;
                edi_val = ((shift * 8u) - shift) & 0xfffffffcU;

                p50 = FIELD(uint32_t, self, 0x50);
                vtable = *(uint32_t *)p50;
                CALL_THIS(*(uint32_t *)(vtable + 0x14), (void *)p50, ebp_val);

                p50 = FIELD(uint32_t, self, 0x50);
                vtable = *(uint32_t *)p50;
                got = CALL_THIS(*(uint32_t *)(vtable + 0xc), (void *)p50, edi_val);

                sum = FIELD(uint32_t, self, 0x5c) + got;
                FIELD(uint32_t, self, 0x5c) = sum;
                if (edi_val != got) {
                    p50 = FIELD(uint32_t, self, 0x50);
                    vtable = *(uint32_t *)p50;
                    got2 = CALL_THIS(*(uint32_t *)(vtable + 0xc), (void *)p50, 0);
                    FIELD(uint32_t, self, 0x5c) =
                        FIELD(uint32_t, self, 0x5c) + got2;
                }
            }
        }
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da1c4), FIELD(uint32_t, self, 0x1c));

    p54 = FIELD(uint32_t, self, 0x54);
    vtable = *(uint32_t *)p54;
    CALL_STD(*(uint32_t *)(vtable + 0x30), (void *)p54, 0, 0, 1);

    p10 = FIELD(uint32_t, self, 0x10);
    base = *(uint32_t *)(p10 + 4);
    qaddr = base + (uint32_t)self + 0x10;
    vtq = *(uint32_t *)qaddr;
    edi_val = CALL_THIS(*(uint32_t *)(vtq + 0x18), (void *)qaddr);

    vtable = *(uint32_t *)self;
    cond = (uint8_t)CALL_THIS(*(uint32_t *)(vtable + 0x14), self);

    while (cond != 0) {
        i6 = CALL_THIS(0x490260, self);

        p10 = FIELD(uint32_t, self, 0x10);
        base = *(uint32_t *)(p10 + 4);
        qaddr = base + (uint32_t)self + 0x10;
        vtq = *(uint32_t *)qaddr;
        got = CALL_THIS(*(uint32_t *)(vtq + 0x24), (void *)qaddr);

        diff = (int32_t)(edi_val - got);
        if (diff < -200 || diff > 200 || i6 != 1) {
            vtable = *(uint32_t *)self;
            cond = (uint8_t)CALL_THIS(*(uint32_t *)(vtable + 0x14), self);
            continue;
        }

        goto found;
    }

    p54 = FIELD(uint32_t, self, 0x54);
    vtable = *(uint32_t *)p54;
    CALL_STD(*(uint32_t *)(vtable + 0x48), (void *)p54);
    FIELD(uint8_t, self, 0x17) = 1;
    return;

found:
    for (;;) {
        p10 = FIELD(uint32_t, self, 0x10);
        base = *(uint32_t *)(p10 + 4);
        qaddr = base + (uint32_t)self + 0x10;
        vtq = *(uint32_t *)qaddr;
        got = CALL_THIS(*(uint32_t *)(vtq + 0x24), (void *)qaddr);

        diff = (int32_t)(edi_val - got);
        if (diff < -100 || diff > 100) {
            vtable = *(uint32_t *)self;
            CALL_THIS(*(uint32_t *)(vtable + 0x1c), self, 0x14);
            continue;
        }
        break;
    }

    p54 = FIELD(uint32_t, self, 0x54);
    vtable = *(uint32_t *)p54;
    CALL_STD(*(uint32_t *)(vtable + 0x48), (void *)p54);

    vtable = *(uint32_t *)self;
    cond = (uint8_t)CALL_THIS(*(uint32_t *)(vtable + 0x14), self);

    if (cond != 0) {
        do {
            vtable = *(uint32_t *)self;
            CALL_THIS(*(uint32_t *)(vtable + 0x1c), self, 0x14);
            vtable = *(uint32_t *)self;
            cond = (uint8_t)CALL_THIS(*(uint32_t *)(vtable + 0x14), self);
        } while (cond != 0);
    }

    FIELD(uint8_t, self, 0x17) = 1;
}
