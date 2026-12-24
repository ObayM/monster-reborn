#include "../decomp.h"

/* Constructs the large game object, initializing base classes, members, its path strings and a shared ref. */
GAME_FN(0x442640, THISCALL, uint32_t, sub_442640, (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t temp[4];      /* SharedRef temporary, originally [frame+0x1c] */
    uint32_t str1[4];      /* path string "duel/card/icon.txt", originated at [frame+0x3c] */
    uint32_t str2[4];      /* path string "Mege/y/", originated at [frame+0x2c] */
    uint32_t buf[4];       /* 16-byte by-value object, originated at [esp-0x10] */
    uint32_t arg1_spill;   /* value occupying the arg1 slot when passed as allocator ref */
    uint8_t dummy_alloc;   /* uninitialized allocator byte passed to string ctor */
    uint32_t ret1, ret2, vt, method, glob, sr;
    uint32_t a1, a2;
    uint8_t *edi;

    temp[0] = temp[1] = temp[2] = temp[3] = 0;
    str1[0] = str1[1] = str1[2] = str1[3] = 0;
    str2[0] = str2[1] = str2[2] = str2[3] = 0;
    buf[0] = buf[1] = buf[2] = buf[3] = 0;
    arg1_spill = (uint32_t)self + 0x174;
    dummy_alloc = ORIG_STACK(uint8_t, 0x13);

    CALL_THIS(0x43ff80, self);

    FIELD(uint8_t, self, 0x34) = (uint8_t)arg1;
    CALL_THIS(0x402850, self + 0x34, 0);

    CALL_THIS(0x43f880, self + 0x48);
    CALL_THIS(0x41ae80, self + 0x5c);

    FIELD(uint32_t, self, 0) = 0x5dad30;
    CALL_THIS(0x487e70, self, arg1, 0);

    edi = self + 0xe8;
    CALL_THIS(0x549520, edi);
    FIELD(uint32_t, edi, 0) = 0x5da504;
    CALL_THIS(0x44c710, edi + 0x5c);
    FIELD(uint32_t, edi, 0) = 0x5da4b0;
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;
    FIELD(uint8_t, edi, 0x7c) = (uint8_t)(uint32_t)edi;
    CALL_THIS(0x402850, edi + 0x7c, 0);
    FIELD(uint32_t, edi, 0) = 0x5da45c;

    FIELD(uint32_t, self, 0x17c) = 0;
    FIELD(uint32_t, self, 0x178) = 0x5da9f0;
    FIELD(uint32_t, self, 0x184) = 0;
    FIELD(uint32_t, self, 0x180) = 0;
    FIELD(uint32_t, self, 0x174) = 0x5da8b4;

    glob = GAME_VAR(uint32_t, 0x5f33d4);
    vt = FIELD(uint32_t, (void *)glob, 0);
    method = FIELD(uint32_t, (void *)vt, 4);
    sr = CALL_THIS(method, (void *)glob, (uint32_t)temp);
    CALL_THIS(0x4433f0, self + 0x178, sr);

    temp[0] = 0x5da9f0;
    CALL_THIS(0x443050, temp);
    temp[0] = 0x5da448;

    a1 = FIELD(uint32_t, self, 0x2c);
    a2 = FIELD(uint32_t, self, 0x30) + 0x40;
    FIELD(uint32_t, self, 0) = 0x5daef8;
    CALL_THIS(0x488140, self, a1, a2);

    ret1 = CALL_THIS(0x40e960, str1, 0x5eb8b4, (uint32_t)&arg1_spill);
    ret2 = CALL_THIS(0x40e960, str2, 0x5eb5e0, (uint32_t)&dummy_alloc);

    CALL_CDECL(0x40eed0, (uint32_t)buf, ret2, ret1);

    vt = FIELD(uint32_t, edi, 0);
    method = FIELD(uint32_t, (void *)vt, 0);
    CALL_THIS(method, edi, buf[0], buf[1], buf[2], buf[3]);

    CALL_THIS(0x402850, str2, 1);
    CALL_THIS(0x402850, str1, 1);

    FIELD(uint32_t, self, 0x188) = 0xffffffff;
    FIELD(uint32_t, self, 0x18c) = 0xffffffff;
    FIELD(uint32_t, self, 0x190) = 0;
    FIELD(uint32_t, self, 0x198) = arg2;
    FIELD(uint32_t, self, 0x194) = 0;
    FIELD(uint32_t, self, 0x19c) = arg3;

    return (uint32_t)self;
}
