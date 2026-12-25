#include "../decomp.h"

/* the compiler's division by 1000, which MSVC turned into a multiply */
static uint32_t magic_div1000(uint32_t x)
{
    int64_t prod = (int64_t)(int32_t)0x10624dd3 * (int64_t)(int32_t)x;
    uint32_t hi = (uint32_t)((uint64_t)prod >> 32);
    uint32_t sar6 = (hi >> 6) | ((hi & 0x80000000u) ? 0xFC000000u : 0u);
    return sar6 + (sar6 >> 31);
}

/* advances the result cut-in and finishes once its sound has stopped */
GAME_FN(0x416050, THISCALL, uint32_t, BustUpResult_Update, (uint8_t *self))
{
    uint8_t *base = (uint8_t *)(uintptr_t)(uint32_t)Game_Instance + 0x38c;
    uint32_t *slotA = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
    uint32_t *slotB = (uint32_t *)((uint8_t *)guest_frame() + 0x14);
    uint32_t pb;
    uint32_t v10;

    if (FIELD(uint32_t, base, 0x28) == 0) {
        uint32_t r = CALL(Surface_MakeNew);
        uint32_t vt = FIELD(uint32_t, base, 0x24);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 4), base + 0x24);
        if (r != 0) {
            FIELD(uint32_t, base, 0x28) = r;
            FIELD(uint32_t, base, 0x30) = (uint32_t)(uintptr_t)(base + 0x24);
            FIELD(uint32_t, base, 0x2c) = (uint32_t)(uintptr_t)(base + 0x24);
        }
        {
            uint32_t o = FIELD(uint32_t, base, 0x28);
            uint32_t ovt = FIELD(uint32_t, (void *)(uintptr_t)o, 0);
            CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)ovt, 0x68), (void *)(uintptr_t)o,
                      0x320, 0x258, 0);
            o = FIELD(uint32_t, base, 0x28);
            *(uint8_t *)((uintptr_t)o + 0x7a) = 1;
        }
    }

    pb = FIELD(uint32_t, base, 0x28);

    if (FIELD(uint32_t, self, 0x10) == 0) {
        uint8_t *emb = self + 0x1c;
        uint32_t obj6c, vt6c, idx, emvt, arr, idx2, idx3, p7c, pbvt, val, emvt2;

        *slotA = 0;
        obj6c = FIELD(uint32_t, self, 0x6c);
        vt6c = FIELD(uint32_t, (void *)(uintptr_t)obj6c, 0);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt6c, 0), (void *)(uintptr_t)obj6c, slotA);

        idx = *slotA;
        emvt = FIELD(uint32_t, emb, 0);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)emvt, 8), emb, idx, 0xffffffffu);

        arr = FIELD(uint32_t, emb, 0x28);
        idx2 = *slotA;
        FIELD(uint32_t, (void *)(uintptr_t)arr, idx2 * 4) = 0;

        p7c = FIELD(uint32_t, emb, 0x60);
        idx3 = *slotA;
        pbvt = FIELD(uint32_t, (void *)(uintptr_t)pb, 0);
        val = FIELD(uint32_t, (void *)(uintptr_t)p7c, idx3 * 8 + 4);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)pbvt, 0xc), (void *)(uintptr_t)pb,
                  val, 0, 0, 0, 0, 0);

        emvt2 = FIELD(uint32_t, emb, 0);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)emvt2, 0xc), emb, 0);
    }

    if (FIELD(uint32_t, self, 0x10) == 0x60) {
        uint8_t *emb = self + 0x1c;
        uint32_t v24, ebx1, obj6c, vt6c, idx, emvt, arr44, idx2, idx3;
        uint32_t pvt, rem, q, p7c, val;
        uint32_t idxA, arr24b, ebx2, obj6c_b, vt2, idxb, emvtb, arr44b, idxb2;
        uint32_t pvt2, rem2, q2, p7cb, val2, sum14_18;

        v24 = FIELD(uint32_t, self, 0x24);
        ebx1 = FIELD(uint32_t, v24, 0xc);
        *slotA = 1;
        *slotB = ebx1;

        obj6c = FIELD(uint32_t, self, 0x6c);
        vt6c = FIELD(uint32_t, (void *)(uintptr_t)obj6c, 0);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt6c, 0), (void *)(uintptr_t)obj6c, slotA);

        idx = *slotA;
        emvt = FIELD(uint32_t, emb, 0);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)emvt, 8), emb, idx, 0xffffffffu);

        arr44 = FIELD(uint32_t, emb, 0x28);
        idx2 = *slotA;
        FIELD(uint32_t, (void *)(uintptr_t)arr44, idx2 * 4) = 0;

        rem = (uint32_t)((int32_t)ebx1 % 1000);
        pvt = FIELD(uint32_t, (void *)(uintptr_t)pb, 0);
        q = magic_div1000(*slotB);
        *slotB = pvt;

        idx3 = *slotA;
        p7c = FIELD(uint32_t, emb, 0x60);
        val = FIELD(uint32_t, (void *)(uintptr_t)p7c, idx3 * 8 + 4);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)pvt, 0x4c), (void *)(uintptr_t)pb,
                  val, q, rem, 0, 0, 0);

        idxA = FIELD(uint32_t, self, 0x18) + 8;
        *slotA = idxA;
        arr24b = FIELD(uint32_t, self, 0x24);
        ebx2 = FIELD(uint32_t, (void *)(uintptr_t)arr24b, idxA * 8 + 4);
        obj6c_b = FIELD(uint32_t, self, 0x6c);
        *slotB = ebx2;
        vt2 = FIELD(uint32_t, (void *)(uintptr_t)obj6c_b, 0);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt2, 0), (void *)(uintptr_t)obj6c_b, slotA);

        idxb = *slotA;
        emvtb = FIELD(uint32_t, emb, 0);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)emvtb, 8), emb, idxb, 0xffffffffu);

        arr44b = FIELD(uint32_t, emb, 0x28);
        idxb2 = *slotA;
        FIELD(uint32_t, (void *)(uintptr_t)arr44b, idxb2 * 4) = 0;

        rem2 = (uint32_t)((int32_t)ebx2 % 1000);
        pvt2 = FIELD(uint32_t, (void *)(uintptr_t)pb, 0);
        q2 = magic_div1000(*slotB);

        idx3 = *slotA;
        p7cb = FIELD(uint32_t, emb, 0x60);
        val2 = FIELD(uint32_t, (void *)(uintptr_t)p7cb, idx3 * 8 + 4);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)pvt2, 8), (void *)(uintptr_t)pb,
                  val2, q2, rem2, 0, 0, 0);

        sum14_18 = FIELD(uint32_t, self, 0x14) + FIELD(uint32_t, self, 0x18);
        CALL(Sound_Play, sum14_18, 0);
    }

    v10 = FIELD(uint32_t, self, 0x10);
    if ((int32_t)v10 > 0x1e0 && (int32_t)v10 < 0x10000) {
        uint32_t s = FIELD(uint32_t, self, 0x18) + FIELD(uint32_t, self, 0x14);
        uint32_t r = CALL(Audio_IsFinished, s);
        if ((r & 0xff) != 0) {
            FIELD(uint32_t, self, 0x10) = 0x10000;
        }
    }

    v10 = FIELD(uint32_t, self, 0x10) + 4;
    FIELD(uint32_t, self, 0x10) = v10;
    return v10;
}
