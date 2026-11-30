#include "../decomp.h"

/* constructor: base init, then on first instance creates the global deck object and calls its virtual loader with a path string */
GAME_FN(0x43d090, THISCALL, uint32_t *, sub_43d090, (uint32_t *self)) {
    uint8_t l36;
    uint8_t l35;
    uint32_t strB[4];
    uint32_t strA[4];
    uint32_t arg[4];
    uint32_t old;
    uint32_t *obj;
    uint32_t r1, r2;

    CALL_THIS(0x4182e0, self, 0);
    self[0x2e] = 0;
    self[0] = 0x5dac94;
    self[3] = 0x100;
    *(uint8_t *)(self + 1) = 0;
    old = GAME_VAR(uint32_t, 0x5f3020);
    GAME_VAR(uint32_t, 0x5f3020) = old + 1;
    if (old == 0) {
        obj = (uint32_t *)CALL_CDECL(0x54a1d0, 0x8c);
        if (obj != NULL) {
            CALL_THIS(0x417f80, obj);
            CALL_THIS(0x44c710, (uint8_t *)obj + 0x5c);
            obj[0] = 0x5da4b0;
            *(uint8_t *)(obj + 0x1b) = 0;
            obj[0x1e] = 0;
            obj[0x1d] = 0;
            obj[0x1c] = 0;
            *(uint8_t *)(obj + 0x1f) = l36;
            CALL_THIS(0x402850, obj + 0x1f, 0);
            obj[0] = 0x5da45c;
        }
        GAME_VAR(uint32_t *, 0x5f3024) = obj;
        r1 = CALL_THIS(0x40e960, strA, (const char *)0x5eba20, &l36);
        r2 = CALL_THIS(0x40e960, strB, (const char *)0x5eb5e0, &l35);
        CALL_CDECL(0x40eed0, arg, r2, r1);
        CALL_THIS(((uint32_t *)obj[0])[0], obj, arg[0], arg[1], arg[2], arg[3]);
        CALL_THIS(0x402850, strB, 1);
        CALL_THIS(0x402850, strA, 1);
    }
    self[0] = 0x5dac74;
    self[3] = 0xff;
    return self;
}
