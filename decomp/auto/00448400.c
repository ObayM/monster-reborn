#include "../decomp.h"

/* Initializes a large game object and its contained subobjects. */
GAME_FN(0x448400, THISCALL, uint32_t, sub_448400, (uint8_t *self)) {
    uint8_t *p;
    uint32_t v;

    FIELD(uint32_t, self, 0x000) = 0x5dafbc;

    p = self + 0xfd4;
    FIELD(uint32_t, p, 0) = 0x5db058;
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = 0x5da448;

    p = self + 0xfc4;
    FIELD(uint32_t, p, 0) = 0x5db050;
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = 0x5da448;

    p = self + 0xfb4;
    FIELD(uint32_t, p, 0) = 0x5db048;
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = 0x5da448;

    p = self + 0xf9c;
    FIELD(uint32_t, p, 0) = 0x5da9f0;
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = 0x5da448;
    FIELD(uint32_t, self, 0xf98) = 0x5da8dc;

    p = self + 0xf88;
    FIELD(uint32_t, p, 0) = 0x5da9f0;
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = 0x5da448;
    FIELD(uint32_t, self, 0xf84) = 0x5da8dc;

    CALL(SharedRef_Destroy_448d30, self + 0xf58);
    CALL(sub_40ddb0, self + 0xecc);
    CALL(sub_45cfe0, self + 0xebc);

    CALL(SharedRef_Destroy_448d30, self + 0xe90);
    CALL(sub_40ddb0, self + 0xe04);
    CALL(sub_45cfe0, self + 0xdf4);

    p = self + 0xde4;
    FIELD(uint32_t, p, 0) = 0x5da904;
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = 0x5da448;

    p = self + 0xdd4;
    FIELD(uint32_t, p, 0) = 0x5da904;
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = 0x5da448;

    CALL(Vector_DestroyAll, self + 0xdc4);

    CALL(sub_4486a0, self + 0x3c4);
    CALL(sub_41aad0, self + 0x2e8);
    CALL(Buffer_Free_45b9f0, self + 0x2d8);
    CALL(RefString_Release, self + 0x2c0, 1);
    CALL(RefString_Release, self + 0x298, 1);
    CALL(RefString_Release, self + 0x288, 1);

    v = FIELD(uint32_t, self, 0x278);
    CALL(sub_54a2d0, v);
    FIELD(uint32_t, self, 0x278) = 0;
    FIELD(uint32_t, self, 0x27c) = 0;
    FIELD(uint32_t, self, 0x280) = 0;
    CALL(sub_4a9db0, self + 0x1e0);

    CALL(sub_40ddb0, self + 0x154);
    FIELD(uint32_t, self, 0xf0) = 0x5daa98;
    CALL(Obj_Destructor_41cb60, self + 0xf4);

    return CALL(sub_448700, self);
}
