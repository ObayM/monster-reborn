#include "../decomp.h"

/* constructor for a large game object (vtables at 0x0 and 0x8, many embedded sub-objects, registers several global pointers) */
GAME_FN(0x40f670, THISCALL, void *, GameObj_Ctor_40f670, (uint8_t *self)) {
    uint8_t local_19 = 0;
    uint8_t *p;
    uint8_t *q;
    uint8_t *ebp = self + 8;
    uint32_t tmp[4];

    CALL_THIS(0x493f30, self);
    FIELD(uint32_t, ebp, 0) = 0x5da5fc;
    CALL_THIS(0x4a8370, self + 0xc);

    p = self + 0x240;
    FIELD(uint32_t, p, 0) = 0x5da5f4;
    FIELD(uint32_t, p, 4) = (uint32_t)self;
    CALL_CDECL(0x493fe0, p);

    q = self + 0x248;
    CALL_THIS(0x54b0a0, q);
    FIELD(uint8_t, q, 0x20) = 0;
    FIELD(uint32_t, q, 0x24) = 0;
    FIELD(uint32_t, q, 0x28) = 0;
    FIELD(uint32_t, q, 0x2c) = 0;
    FIELD(uint32_t, q, 0x30) = 0;
    FIELD(uint32_t, q, 0) = 0x5da5a8;
    GAME_VAR(uint32_t, 0x5f33e0) = (uint32_t)q;
    CALL_THIS(0x54afc0, q, 1);

    q = self + 0x27c;
    CALL_THIS(0x54b480, q);
    CALL_THIS(0x5476a0, q + 0x54);
    p = q + 0x68;
    CALL_THIS(0x413890, p);
    CALL_THIS(0x486050, p + 0x7c, &local_19);
    FIELD(uint32_t, p, 0) = 0x5da45c;
    CALL_THIS(0x40fbb0, q + 0xf4);
    FIELD(uint8_t, q, 0x10d) = 1;
    FIELD(uint32_t, q, 0) = 0x5da594;
    GAME_VAR(uint32_t, 0x5f33e4) = (uint32_t)q;
    FIELD(uint8_t, q, 0x40) = 0;
    FIELD(uint8_t, q, 0x41) = 1;
    FIELD(uint32_t, q, 0x108) = 0;
    FIELD(uint8_t, q, 0x10c) = 0;
    CALL_THIS(0x54b5c0, q, 1);

    q = self + 0x38c;
    CALL_THIS(0x55d450, q);
    FIELD(uint32_t, q, 0) = 0x5da590;
    CALL_THIS(0x4797e0, self + 0x410);

    p = self + 0xe0c;
    FIELD(uint32_t, p, 0x118) = 0;
    FIELD(uint8_t, p, 0x120) = 0;
    FIELD(uint8_t, p, 0x121) = 0;
    FIELD(uint8_t, p, 0x122) = 0;
    FIELD(uint32_t, p, 0x124) = 0;
    FIELD(uint32_t, p, 0) = 0x5da58c;
    GAME_VAR(uint32_t, 0x5f33c0) = (uint32_t)p;
    FIELD(uint8_t, p, 0x114) = 0;
    FIELD(uint32_t, p, 0xc) = 0;
    FIELD(uint32_t, p, 0x11c) = 0;
    CALL_CDECL(0x493fe0, p);

    CALL_THIS(0x5c0070, self + 0xf34);
    q = self + 0xf38;
    FIELD(uint8_t, q, 0) = local_19;
    CALL_THIS(0x402850, q, 0);
    CALL_THIS(0x44c710, q + 0x10);
    CALL_THIS(0x40e960, tmp, 0x5eb64c, &local_19);
    GAME_VAR(uint32_t, 0x5f33f8) = (uint32_t)q;
    CALL_THIS(0x40fef0, q, tmp[0], tmp[1], tmp[2], tmp[3]);

    p = self + 0xf58;
    FIELD(uint32_t, p, 0) = 0x5da584;
    GAME_VAR(uint32_t, 0x5f301c) = (uint32_t)p;
    p = self + 0xf5c;
    FIELD(uint8_t, p, 4) = 1;
    FIELD(uint32_t, p, 8) = 0;
    FIELD(uint32_t, p, 0) = 0x5da57c;
    GAME_VAR(uint32_t, 0x5f32f0) = (uint32_t)p;

    q = self + 0xf68;
    CALL_THIS(0x44c710, q + 4);
    CALL_THIS(0x40f950, q + 0x14);
    CALL_THIS(0x410060, q + 0x34);
    CALL_THIS(0x486050, q + 0x78, &local_19);
    GAME_VAR(uint32_t, 0x5f3248) = (uint32_t)q;
    CALL_THIS(0x410270, q);

    CALL_THIS(0x443460, self + 0xff8);
    FIELD(uint32_t, self, 0) = 0x5da574;
    FIELD(uint32_t, ebp, 0) = 0x5da570;
    GAME_VAR(uint32_t, 0x5f2fb8) = (uint32_t)self;
    FIELD(uint8_t, self, 0x1068) = 1;
    CALL_CDECL(0x493fe0, self ? (uint32_t)ebp : 0);
    return self;
}
