#include "../decomp.h"

/* Constructs the large game object, initializing base classes, subobjects, path strings and final fields. */
GAME_FN(0x442640, THISCALL, uint32_t, sub_442640, (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint8_t *frame;
    uint8_t *edi;
    uint8_t al;
    uint8_t dl;
    uint32_t a1, a2;
    uint32_t ret1, ret2;
    uint32_t glob, vt, method, sr;
    uint32_t b0, b1, b2, b3;
    uint32_t ecx_val, eax_val;
    uint32_t buf[4];

    frame = (uint8_t *)guest_frame();
    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;

    FIELD(uint32_t, frame, 0x14) = (uint32_t)self;
    CALL_THIS(0x43ff80, self);

    al = FIELD(uint8_t, frame, 0x5c);
    FIELD(uint8_t, self, 0x34) = al;
    CALL_THIS(0x402850, self + 0x34, 0);

    CALL_THIS(0x43f880, self + 0x48);
    CALL_THIS(0x41ae80, self + 0x5c);

    a1 = FIELD(uint32_t, frame, 0x5c);
    FIELD(uint32_t, self, 0) = 0x5dad30;
    CALL_THIS(0x487e70, self, a1, 0);

    edi = self + 0xe8;
    FIELD(uint32_t, frame, 0x5c) = (uint32_t)edi;
    CALL_THIS(0x549520, edi);
    FIELD(uint32_t, edi, 0) = 0x5da504;

    CALL_THIS(0x44c710, edi + 0x5c);
    FIELD(uint32_t, edi, 0) = 0x5da4b0;
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;

    dl = FIELD(uint8_t, frame, 0x5c);
    FIELD(uint8_t, edi, 0x7c) = dl;
    CALL_THIS(0x402850, edi + 0x7c, 0);
    FIELD(uint32_t, edi, 0) = 0x5da45c;

    FIELD(uint32_t, frame, 0x5c) = (uint32_t)(self + 0x174);
    FIELD(uint32_t, self, 0x17c) = 0;
    FIELD(uint32_t, self, 0x178) = 0x5da9f0;
    FIELD(uint32_t, self, 0x184) = 0;
    FIELD(uint32_t, self, 0x180) = 0;
    FIELD(uint32_t, self, 0x174) = 0x5da8b4;

    glob = GAME_VAR(uint32_t, 0x5f33d4);
    vt = FIELD(uint32_t, (uint8_t *)glob, 0);
    method = FIELD(uint32_t, (uint8_t *)vt, 4);
    sr = CALL_THIS(method, (uint8_t *)glob, (uint32_t)(frame + 0x1c));
    CALL_THIS(0x4433f0, self + 0x178, sr);

    FIELD(uint32_t, frame, 0x1c) = 0x5da9f0;
    CALL_THIS(0x443050, frame + 0x1c);
    FIELD(uint32_t, frame, 0x1c) = 0x5da448;

    a2 = FIELD(uint32_t, self, 0x30);
    a1 = FIELD(uint32_t, self, 0x2c);
    a2 += 0x40;
    FIELD(uint32_t, self, 0) = 0x5daef8;
    CALL_THIS(0x488140, self, a1, a2);

    ret1 = CALL_THIS(0x40e960, frame + 0x3c, 0x5eb8b4, (uint32_t)(frame + 0x5c));
    ret2 = CALL_THIS(0x40e960, frame + 0x2c, 0x5eb5e0, (uint32_t)(frame + 0x13));

    FIELD(uint32_t, frame, 0x18) = (uint32_t)(frame - 0x10);
    CALL_CDECL(0x40eed0, (uint32_t)buf, ret2, ret1);

    vt = FIELD(uint32_t, edi, 0);
    method = FIELD(uint32_t, (uint8_t *)vt, 0);
    b0 = buf[0];
    b1 = buf[1];
    b2 = buf[2];
    b3 = buf[3];
    CALL_THIS(method, edi, b0, b1, b2, b3);

    CALL_THIS(0x402850, frame + 0x2c, 1);
    CALL_THIS(0x402850, frame + 0x3c, 1);

    ecx_val = FIELD(uint32_t, frame, 0x64);
    FIELD(uint32_t, self, 0x188) = 0xffffffff;
    FIELD(uint32_t, self, 0x18c) = 0xffffffff;
    eax_val = FIELD(uint32_t, frame, 0x60);
    FIELD(uint32_t, self, 0x190) = 0;
    FIELD(uint32_t, self, 0x198) = eax_val;
    FIELD(uint32_t, self, 0x194) = 0;
    FIELD(uint32_t, self, 0x19c) = ecx_val;

    return (uint32_t)self;
}
