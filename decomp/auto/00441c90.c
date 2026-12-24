#include "../decomp.h"

/* constructs a duel card icon object, initializing its subobjects and strings */
GAME_FN(0x441c90, THISCALL, uint8_t *, DuelCardIcon_Ctor_441c90, (uint8_t *self, uint32_t arg)) {
    uint32_t local1c[4];
    uint32_t str1[4];
    uint32_t str2[4];
    uint32_t temp[4];
    uint32_t arg_shadow;
    uint8_t alloc2;
    uint8_t *edi;
    uint32_t s1, s2;
    uint32_t g, gvt, gfn, other;
    uint32_t f2c, f30, v;
    uint32_t vtable_edi, vfn;

    CALL_THIS(0x43ff80, self);

    FIELD(uint8_t, self, 0x34) = (uint8_t)arg;
    CALL_THIS(0x402850, self + 0x34, 0);

    CALL_THIS(0x43f880, self + 0x48);
    CALL_THIS(0x41ae80, self + 0x5c);

    FIELD(uint32_t, self, 0x00) = 0x5dad30;
    CALL_THIS(0x487e70, self, arg, 0);

    edi = self + 0xe8;
    CALL_THIS(0x549520, edi);
    FIELD(uint32_t, edi, 0x00) = 0x5da504;

    CALL_THIS(0x44c710, edi + 0x5c);
    FIELD(uint32_t, edi, 0x00) = 0x5da4b0;
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;

    FIELD(uint8_t, edi, 0x7c) = (uint8_t)(uint32_t)edi;
    CALL_THIS(0x402850, edi + 0x7c, 0);
    FIELD(uint32_t, edi, 0x00) = 0x5da45c;

    FIELD(uint32_t, self, 0x17c) = 0;
    FIELD(uint32_t, self, 0x178) = 0x5da9f0;
    FIELD(uint32_t, self, 0x184) = 0;
    FIELD(uint32_t, self, 0x180) = 0;
    FIELD(uint32_t, self, 0x174) = 0x5da8b4;

    g = GAME_VAR(uint32_t, 0x5f33d4);
    gvt = *(uint32_t *)g;
    gfn = *(uint32_t *)(gvt + 4);
    other = CALL_THIS(gfn, (void *)g, local1c);
    CALL_THIS(0x4433f0, self + 0x178, (void *)other);

    local1c[0] = 0x5da9f0;
    CALL_THIS(0x443050, local1c);
    local1c[0] = 0x5da448;

    f2c = FIELD(uint32_t, self, 0x2c);
    f30 = FIELD(uint32_t, self, 0x30);
    v = f30 + 0x60;
    FIELD(uint32_t, self, 0x00) = 0x5daec0;
    CALL_THIS(0x488140, self, f2c, v);

    arg_shadow = (uint32_t)(self + 0x174);
    s1 = CALL_THIS(0x40e960, str1, (const char *)0x5eb8b4, &arg_shadow);

    alloc2 = ORIG_STACK(uint8_t, 0x13);
    s2 = CALL_THIS(0x40e960, str2, (const char *)0x5eb5e0, &alloc2);

    CALL_CDECL(0x40eed0, temp, s2, s1);

    vtable_edi = FIELD(uint32_t, edi, 0x00);
    vfn = *(uint32_t *)vtable_edi;
    CALL_THIS(vfn, edi, temp[0], temp[1], temp[2], temp[3]);

    CALL_THIS(0x402850, str2, 1);
    CALL_THIS(0x402850, str1, 1);

    FIELD(uint32_t, self, 0x188) = 0xffffffff;
    FIELD(uint32_t, self, 0x18c) = 0xffffffff;
    FIELD(uint32_t, self, 0x190) = 0;

    return self;
}
