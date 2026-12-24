#include "../decomp.h"

/* Constructs the large game object, initializing base classes, subobjects, path strings and final fields. */
GAME_FN(0x442640, THISCALL, uint32_t, sub_442640, (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t tmp[4], str1[4], str2[4], path[4];
    uint8_t alloc;

    CALL_THIS(0x43ff80, self);

    FIELD(uint8_t, self, 0x34) = (uint8_t)arg1;
    CALL_THIS(0x402850, self + 0x34, 0);

    CALL_THIS(0x43f880, self + 0x48);
    CALL_THIS(0x41ae80, self + 0x5c);

    FIELD(uint32_t, self, 0) = 0x5dad30;
    CALL_THIS(0x487e70, self, arg1, 0);

    /* from here the arg1 slot is reused as a scratch pointer */
    uint8_t *list = self + 0xe8;
    arg1 = (uint32_t)(uintptr_t)list;
    CALL_THIS(0x549520, list);
    FIELD(uint32_t, list, 0) = 0x5da504;

    CALL_THIS(0x44c710, list + 0x5c);
    FIELD(uint32_t, list, 0) = 0x5da4b0;
    FIELD(uint8_t, list, 0x6c) = 0;
    FIELD(uint32_t, list, 0x78) = 0;
    FIELD(uint32_t, list, 0x74) = 0;
    FIELD(uint32_t, list, 0x70) = 0;

    FIELD(uint8_t, list, 0x7c) = (uint8_t)arg1;
    CALL_THIS(0x402850, list + 0x7c, 0);
    FIELD(uint32_t, list, 0) = 0x5da45c;

    arg1 = (uint32_t)(uintptr_t)(self + 0x174);
    FIELD(uint32_t, self, 0x17c) = 0;
    FIELD(uint32_t, self, 0x178) = 0x5da9f0;
    FIELD(uint32_t, self, 0x184) = 0;
    FIELD(uint32_t, self, 0x180) = 0;
    FIELD(uint32_t, self, 0x174) = 0x5da8b4;

    uint32_t glob = GAME_VAR(uint32_t, 0x5f33d4);
    uint32_t name = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, glob, 0), 4), glob, tmp);
    CALL_THIS(0x4433f0, self + 0x178, name);

    tmp[0] = 0x5da9f0;
    CALL_THIS(0x443050, tmp);
    tmp[0] = 0x5da448;

    uint32_t a2 = FIELD(uint32_t, self, 0x30) + 0x40;
    uint32_t a1 = FIELD(uint32_t, self, 0x2c);
    FIELD(uint32_t, self, 0) = 0x5daef8;
    CALL_THIS(0x488140, self, a1, a2);

    uint32_t r1 = CALL_THIS(0x40e960, str1, 0x5eb8b4, &arg1);
    uint32_t r2 = CALL_THIS(0x40e960, str2, 0x5eb5e0, &alloc);
    CALL_CDECL(0x40eed0, path, r2, r1);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, list, 0), 0), list, path[0], path[1], path[2], path[3]);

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
