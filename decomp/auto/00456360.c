#include "../decomp.h"

static uint32_t Sar16_456360(uint32_t x)
{
    return (x >> 16) | ((x & 0x80000000u) ? 0xFFFF0000u : 0u);
}

/* Updates two state fields and, once a threshold is exceeded, performs two staged object updates. */
GAME_FN(0x456360, THISCALL, uint32_t, sub_456360, (uint8_t *self, uint8_t *arg0))
{
    volatile uint32_t slot8;
    volatile uint32_t slot0c = ORIG_STACK(uint32_t, 0x0c);
    volatile uint32_t slot10 = ORIG_STACK(uint32_t, 0x10);
    uint32_t flag;
    uint32_t val;
    uint32_t ebxv;
    uint32_t idx;
    uint32_t tbl;
    uint32_t tblidx;
    uint32_t glob;
    uint32_t idxcalc;
    uint32_t argObjAddr;
    uint32_t arg2;
    uint32_t arg3;
    uint32_t product;
    int32_t halfval;
    int32_t half10;
    uint8_t *obj;
    uint8_t *sub;
    uint8_t *base;
    uint8_t *objA;
    uint8_t *finalObj;
    uint32_t *arr;
    uint32_t *vt;
    uint32_t *vtA;

    flag = 0;
    if (CALL(CheckCondition_5bdad0) != 0) {
        if (CALL(List_AnyPredicateTrue_44ba10) == 0) {
            flag = 1;
        }
    }
    *(uint32_t *)(self + 0x10) = flag;

    val = *(uint32_t *)(self + 0x14);
    if (flag != 0) {
        if ((int32_t)val < 0x100) {
            val += 4u;
            *(uint32_t *)(self + 0x14) = val;
        }
    } else {
        if ((int32_t)val > 0) {
            val -= 4u;
            *(uint32_t *)(self + 0x14) = val;
        }
    }

    val = *(uint32_t *)(self + 0x14);
    if ((int32_t)val <= 0x0e0) {
        return val;
    }

    ebxv = val * 8u - 0x700u;
    obj = *(uint8_t **)(self + 0x68);
    sub = self + 0x18;

    slot8 = 1u;
    vt = *(uint32_t **)obj;
    CALL_THIS(vt[0], obj, (uint32_t)&slot8);

    idx = slot8;
    vt = *(uint32_t **)sub;
    CALL_THIS(vt[2], sub, idx, 0xffffffffu);

    arr = *(uint32_t **)(self + 0x40);
    arr[idx] = 0u;

    base = *(uint8_t **)(self + 0x78);
    objA = *(uint8_t **)(base + idx * 8u + 4u);
    vtA = *(uint32_t **)objA;
    CALL_THIS(vtA[0x0e], objA, (uint32_t)&slot10, (uint32_t)&slot0c);

    obj = *(uint8_t **)(self + 0x68);
    halfval = (int32_t)ebxv / 2;
    idxcalc = (uint32_t)halfval - 0x80u;
    glob = GAME_VAR(uint32_t, 0x005db570);

    slot8 = 1u;
    tblidx = idxcalc & 0x1ffu;
    tbl = (&GAME_VAR(uint32_t, 0x00a52ee8))[tblidx];

    vt = *(uint32_t **)obj;
    CALL_THIS(vt[0], obj, (uint32_t)&slot8);

    idx = slot8;
    vt = *(uint32_t **)sub;
    CALL_THIS(vt[2], sub, idx, 0xffffffffu);

    arr = *(uint32_t **)(self + 0x40);
    arr[idx] = 0u;

    half10 = (int32_t)(uint32_t)slot10 / 2;
    arg2 = glob - (uint32_t)half10;

    product = ((uint32_t)slot0c + 0x10u) * tbl;
    arg3 = Sar16_456360(product) - (uint32_t)slot0c;

    base = *(uint8_t **)(self + 0x78);
    argObjAddr = *(uint32_t *)(base + idx * 8u + 4u);
    finalObj = *(uint8_t **)self;
    vt = *(uint32_t **)arg0;

    return CALL_THIS(vt[0x13], arg0, (uint8_t *)argObjAddr, arg2, arg3, 0u, 0u, 0u);
}
