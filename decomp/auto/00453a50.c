#include "../decomp.h"

/* advances a frame counter and updates the associated placement/entry data for this object */
GAME_FN(0x453a50, THISCALL, uint32_t, ExodiaSpark_Draw, (uint8_t *self, uint8_t *param)) {
    uint8_t *stk = (uint8_t *)guest_frame() + 0x10; /* local 7-dword struct at original esp+0x10 */
    uint8_t *edi;
    uint8_t *obj;
    uint8_t *vt;
    uint8_t *tbl;
    uint8_t *elem;
    uint32_t p8, divisor, v, idx;
    int32_t fc, qv;

    edi = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x1c);
    FIELD(uint32_t, stk, 0) = 1;
    p8 = FIELD(uint32_t, edi, 8);
    obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x50);
    divisor = FIELD(uint32_t, (uint8_t *)(uintptr_t)p8, 0xc);

    vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), obj, (uint32_t)(uintptr_t)stk);

    v = FIELD(uint32_t, stk, 0);
    vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0);
    CALL_THIS(FIELD(uint32_t, vt, 8), edi, v, 0xffffffffu);

    tbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x28);
    v = FIELD(uint32_t, stk, 0);
    FIELD(uint32_t, tbl, v * 4) = 0;

    tbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x60);
    v = FIELD(uint32_t, stk, 0);
    elem = (uint8_t *)(uintptr_t)FIELD(uint32_t, tbl, v * 8 + 4);
    vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, elem, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x38), elem,
              (uint32_t)(uintptr_t)(stk + 4),
              (uint32_t)(uintptr_t)(stk + 8));

    fc = (int32_t)FIELD(uint32_t, self, 0x10);
    qv = (int32_t)FIELD(uint32_t, stk, 4) / (int32_t)divisor;

    edi = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x1c);
    FIELD(uint32_t, stk, 0x10) = 0;
    FIELD(uint32_t, stk, 0) = 1;
    {
        uint32_t prod1 = (uint32_t)fc * (uint32_t)qv;
        uint32_t prod2 = ((uint32_t)fc + 1u) * (uint32_t)qv;
        uint32_t e8;
        FIELD(uint32_t, stk, 4) = (uint32_t)qv;
        e8 = FIELD(uint32_t, stk, 8);
        FIELD(uint32_t, stk, 0xc) = prod1;
        FIELD(uint32_t, stk, 0x14) = prod2;
        FIELD(uint32_t, stk, 0x18) = e8;
    }

    obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x50);
    vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), obj, (uint32_t)(uintptr_t)stk);

    v = FIELD(uint32_t, stk, 0);
    vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0);
    CALL_THIS(FIELD(uint32_t, vt, 8), edi, v, 0xffffffffu);

    tbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x28);
    v = FIELD(uint32_t, stk, 0);
    FIELD(uint32_t, tbl, v * 4) = 0;

    {
        uint32_t arg3 = FIELD(uint32_t, self, 0x18) - FIELD(uint32_t, stk, 8);
        int32_t half = (int32_t)FIELD(uint32_t, stk, 4) / 2;
        uint32_t arg2 = FIELD(uint32_t, self, 0x14) - (uint32_t)half;
        uint8_t *elems = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x60);
        uint32_t arg1;
        uint8_t *pvt;
        idx = FIELD(uint32_t, stk, 0);
        arg1 = FIELD(uint32_t, elems, idx * 8 + 4);
        pvt = (uint8_t *)(uintptr_t)FIELD(uint32_t, param, 0);
        CALL_THIS(FIELD(uint32_t, pvt, 8), param, arg1, arg2, arg3,
                  (uint32_t)(uintptr_t)(stk + 0xc), 0, 0);
    }

    v = FIELD(uint32_t, self, 0x10) + 1u;
    FIELD(uint32_t, self, 0x10) = v;
    FIELD(uint8_t, self, 4) = ((int32_t)v < (int32_t)divisor) ? 1 : 0;
    return v;
}
