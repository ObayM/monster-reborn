#include "../decomp.h"

/* computes a clamped selector from the embedded object and the 16-byte entry list */
GAME_FN(0x470fe0, THISCALL, int32_t, sub_470fe0, (uint8_t *self)) {
    int32_t out[2];
    uint8_t *obj;
    uint8_t *edi;
    uint32_t vtbl;
    uint32_t fn;
    uint32_t ebx;
    uint32_t vret;
    uint32_t val;
    uint32_t eax;
    uint32_t start;
    int32_t q;

    obj = (uint8_t *)FIELD(uint32_t, self, 0x9c);
    vtbl = FIELD(uint32_t, obj, 0);
    fn = FIELD(uint32_t, (uint8_t *)vtbl, 4);
    CALL_THIS(fn, obj, &out[1], &out[0]);

    start = FIELD(uint32_t, self, 0xdc8);
    if (start == 0) {
        ebx = 0;
    } else {
        ebx = (uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xdcc) - start)) >> 4);
    }

    edi = self + 0xf0;
    vtbl = FIELD(uint32_t, edi, 0);
    fn = FIELD(uint32_t, (uint8_t *)vtbl, 0x2c);
    vret = CALL_THIS(fn, edi);
    val = (uint32_t)out[0] - FIELD(uint32_t, self, 0x270) - 0x4cU;
    q = ((int32_t)val) / 17;
    eax = (uint32_t)q + vret;
    ebx = ebx - 1U;
    if ((int32_t)eax < (int32_t)ebx) {
        vtbl = FIELD(uint32_t, edi, 0);
        fn = FIELD(uint32_t, (uint8_t *)vtbl, 0x2c);
        vret = CALL_THIS(fn, edi);
        val = (uint32_t)out[0] - FIELD(uint32_t, self, 0x270) - 0x4cU;
        q = ((int32_t)val) / 17;
        eax = (uint32_t)q + vret;
    } else {
        start = FIELD(uint32_t, self, 0xdc8);
        if (start == 0) {
            eax = 0;
        } else {
            eax = (uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xdcc) - start)) >> 4);
        }
        eax = eax - 1U;
    }

    if ((int32_t)eax <= 0) {
        return 0;
    }

    start = FIELD(uint32_t, self, 0xdc8);
    if (start == 0) {
        ebx = 0;
    } else {
        ebx = (uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xdcc) - start)) >> 4);
    }

    vtbl = FIELD(uint32_t, edi, 0);
    fn = FIELD(uint32_t, (uint8_t *)vtbl, 0x2c);
    vret = CALL_THIS(fn, edi);
    val = (uint32_t)out[0] - FIELD(uint32_t, self, 0x270) - 0x4cU;
    q = ((int32_t)val) / 17;
    eax = (uint32_t)q + vret;
    ebx = ebx - 1U;
    if ((int32_t)eax < (int32_t)ebx) {
        vtbl = FIELD(uint32_t, edi, 0);
        fn = FIELD(uint32_t, (uint8_t *)vtbl, 0x2c);
        vret = CALL_THIS(fn, edi);
        val = (uint32_t)out[0] - FIELD(uint32_t, self, 0x270) - 0x4cU;
        q = ((int32_t)val) / 17;
        eax = (uint32_t)q + vret;
        return (int32_t)eax;
    }

    start = FIELD(uint32_t, self, 0xdc8);
    if (start == 0) {
        return -1;
    }
    ebx = (uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xdcc) - start)) >> 4);
    return (int32_t)(ebx - 1U);
}
