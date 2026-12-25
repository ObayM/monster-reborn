#include "../decomp.h"

/* constructor for a large game object (vtables at 0x0 and 0x8, many embedded sub-objects, registers several global pointers) */
GAME_FN(0x40f670, THISCALL, void *, GameObj_Ctor, (uint8_t *self)) {
    uint8_t local_19 = 0;
    uint8_t *p;
    uint8_t *q;
    uint8_t *ebp = self + 8;
    uint32_t tmp[4];

    CALL(Object_Init_493f30, self);
    FIELD(uint32_t, ebp, 0) = STR(0x5da5fc, "$<\\");
    CALL(sub_4a8370, self + 0xc);

    p = self + 0x240;
    FIELD(uint32_t, p, 0) = 0x5da5f4;
    FIELD(uint32_t, p, 4) = (uint32_t)self;
    CALL(sub_493fe0, p);

    q = self + 0x248;
    CALL(sub_54b0a0, q);
    FIELD(uint8_t, q, 0x20) = 0;
    FIELD(uint32_t, q, 0x24) = 0;
    FIELD(uint32_t, q, 0x28) = 0;
    FIELD(uint32_t, q, 0x2c) = 0;
    FIELD(uint32_t, q, 0x30) = 0;
    FIELD(uint32_t, q, 0) = 0x5da5a8;
    GAME_VAR(uint32_t, 0x5f33e0) = (uint32_t)q;
    CALL(SetByte_54afc0, q, 1);

    q = self + 0x27c;
    CALL(sub_54b480, q);
    CALL(sub_5476a0, q + 0x54);
    p = q + 0x68;
    CALL(Ctor_413890, p);
    CALL(sub_486050, p + 0x7c, &local_19);
    FIELD(uint32_t, p, 0) = 0x5da45c;
    CALL(sub_40fbb0, q + 0xf4);
    FIELD(uint8_t, q, 0x10d) = 1;
    FIELD(uint32_t, q, 0) = 0x5da594;
    GAME_VAR(uint32_t, Pointer_Object) = (uint32_t)q;
    FIELD(uint8_t, q, 0x40) = 0;
    FIELD(uint8_t, q, 0x41) = 1;
    FIELD(uint32_t, q, 0x108) = 0;
    FIELD(uint8_t, q, 0x10c) = 0;
    CALL(sub_54b5c0, q, 1);

    q = self + 0x38c;
    CALL(sub_55d450, q);
    FIELD(uint32_t, q, 0) = 0x5da590;
    CALL(sub_4797e0, self + 0x410);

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
    CALL(sub_493fe0, p);

    CALL(Identity_5c0070, self + 0xf34);
    q = self + 0xf38;
    FIELD(uint8_t, q, 0) = local_19;
    CALL(RefString_Release, q, 0);
    CALL(sub_44c710, q + 0x10);
    GAME_VAR(uint32_t, 0x5f33f8) = (uint32_t)q;
    CALL(String_Construct, tmp, STR(0x5eb64c, "SOFTWARE\\KONAMI\\Yu-Gi-Oh! Power Of Chaos"), &local_19);
    CALL(Str_AssignRef, q, tmp[0], tmp[1], tmp[2], tmp[3]);

    p = self + 0xf58;
    FIELD(uint32_t, p, 0) = 0x5da584;
    GAME_VAR(uint32_t, 0x5f301c) = (uint32_t)p;
    p = self + 0xf5c;
    FIELD(uint8_t, p, 4) = 1;
    FIELD(uint32_t, p, 8) = 0;
    FIELD(uint32_t, p, 0) = 0x5da57c;
    GAME_VAR(uint32_t, 0x5f32f0) = (uint32_t)p;

    q = self + 0xf68;
    CALL(sub_44c710, q + 4);
    CALL(sub_40f950, q + 0x14);
    CALL(sub_410060, q + 0x34);
    CALL(sub_486050, q + 0x78, &local_19);
    GAME_VAR(uint32_t, 0x5f3248) = (uint32_t)q;
    CALL(sub_410270, q);

    CALL(sub_443460, self + 0xff8);
    FIELD(uint32_t, self, 0) = 0x5da574;
    FIELD(uint32_t, ebp, 0) = 0x5da570;
    GAME_VAR(uint32_t, 0x5f2fb8) = (uint32_t)self;
    FIELD(uint8_t, self, 0x1068) = 1;
    CALL(sub_493fe0, self ? (uint32_t)ebp : 0);
    return self;
}
