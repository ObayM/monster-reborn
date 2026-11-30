#include "../decomp.h"

static uint64_t call3_64_44efd0(uint32_t fn, uint32_t a, uint32_t b, uint32_t c) {
    volatile uint32_t args[3] = {a, b, c};
    uint32_t lo, hi;
    __asm__ volatile(
        "push 8(%[args])\n\t"
        "push 4(%[args])\n\t"
        "push (%[args])\n\t"
        "call *%[fn]\n\t"
        "add $12, %%esp"
        : "=&a"(lo), "=&d"(hi)
        : [fn] "r"(fn), [args] "r"(args)
        : "ecx", "memory", "cc");
    return ((uint64_t)hi << 32) | lo;
}

/* constructor for a duel effect object: sets up sub-objects, builds a path string, calls virtual loader, fills 8 random ring points */
GAME_FN(0x44efd0, THISCALL, uint8_t *, DuelEffect_Ctor_44efd0, (uint8_t *self, uint32_t param_2, uint16_t *param_3)) {
    uint8_t tmp = 0;
    uint32_t C[4];
    uint8_t *edi = self + 0x20;
    uint8_t *ebp = self + 0xac;

    CALL_THIS(0x45cf80, self, 1);
    FIELD(uint32_t, self, 0x10) = 0;
    CALL_THIS(0x417f80, edi);
    CALL_THIS(0x44c710, edi + 0x5c);
    FIELD(uint32_t, edi, 0) = 0x5da4b0;
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;
    CALL_THIS(0x486050, edi + 0x7c, &tmp);
    FIELD(uint32_t, edi, 0) = 0x5da45c;
    CALL_THIS(0x418560, ebp);
    FIELD(uint32_t, ebp, 4) = 0xffffffff;
    CALL_THIS(0x41a700, ebp + 0x8, 0, 0);
    CALL_THIS(0x41a700, ebp + 0x18, 0, 0);
    CALL_THIS(0x41a700, ebp + 0x28, 0, 0);
    CALL_THIS(0x41a700, ebp + 0x38, 0, 0);
    CALL_THIS(0x41a700, ebp + 0x48, 0, 0);

    FIELD(uint32_t, self, 0) = 0x5db2c4;
    FIELD(uint32_t, self, 0xc) = 0x110;
    uint32_t v = *param_3;
    uint64_t r = call3_64_44efd0(0x45c140, v & 1, (v >> 1) & 0x1f, (v >> 6) & 0xff);
    FIELD(uint32_t, self, 0x14) = (uint32_t)r;
    FIELD(uint32_t, self, 0x18) = (uint32_t)(r >> 32);
    FIELD(uint16_t, self, 0x1c) = *param_3;
    uint32_t t = CALL_CDECL(0x402690, param_2);
    FIELD(uint8_t, self, 0x1e) = (t != 0);

    uint8_t strA[16], strB[16];
    uint32_t a = CALL_THIS(0x40e960, strA, (const char *)0x5ebccc, &param_3);
    uint32_t b = CALL_THIS(0x40e960, strB, (const char *)0x5eb5e0, &tmp);
    CALL_CDECL(0x40eed0, C, b, a);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 0), edi, C[0], C[1], C[2], C[3]);
    CALL_THIS(0x402850, strB, 1);
    CALL_THIS(0x402850, strA, 1);

    uint32_t m = (*param_3 & 0x8000) ? 0xffffffffu : 0;
    CALL_THIS(0x41f0c0, ebp, m & param_2);

    int32_t i = 0;
    uint8_t *p = self + 0x108;
    do {
        uint32_t rnd = CALL_THIS(0x55c140, 0x5f25e8);
        int32_t n = (int32_t)((rnd & 0x1f) + 0x10);
        int32_t base = FIELD(int32_t, self, 0x14);
        p += 8;
        int32_t idx = (i + ((i >> 31) & 7)) >> 3;
        i += 0x200;
        int32_t t1 = GAME_VAR(int32_t, 0xa52ee8 + 4 * (idx & 0x1ff));
        int32_t t2 = GAME_VAR(int32_t, 0xa52ee8 + 4 * ((idx - 0x80) & 0x1ff));
        int32_t x = (int32_t)((uint32_t)t1 * (uint32_t)n) >> 16;
        FIELD(int32_t, p, -0xc) = x + base;
        int32_t base2 = FIELD(int32_t, self, 0x18);
        int32_t y = (int32_t)((uint32_t)t2 * (uint32_t)n) >> 16;
        FIELD(int32_t, p, -8) = y + base2;
    } while (i < 0x1000);
    return self;
}
