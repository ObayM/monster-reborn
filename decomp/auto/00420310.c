#include "../decomp.h"

/* initializes session/connection state, resolves a path, and sets timer fields */
GAME_FN(0x420310, THISCALL, uint32_t, sub_420310, (uint8_t *self))
{
    uint32_t p = FIELD(uint32_t, self, 0xc);
    CALL(sub_5664f0, (void *)(p + 0x410));

    uint32_t vt1 = FIELD(uint32_t, (void *)(p + 0x248), 0);
    uint32_t fn1 = FIELD(uint32_t, (void *)vt1, 0x18);
    CALL_THIS(fn1, (void *)(p + 0x248));

    uint32_t A_obj[4] = {0, 0, 0, 0};
    uint32_t B_obj[4] = {0, 0, 0, 0};
    uint32_t temp[4] = {0, 0, 0, 0};
    uint8_t alloc1 = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc2 = ORIG_STACK(uint8_t, 0x13);

    uint32_t resA = CALL(String_Construct, A_obj, (const char *)STR(0x5eb984, "lan_duel/connect.txt"), &alloc1);
    uint32_t resB = CALL(String_Construct, B_obj, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc2);

    CALL(StrCopyAppend_40eed0, temp, resB, resA);

    uint32_t vt2 = FIELD(uint32_t, self, 0x10);
    uint32_t fn2 = FIELD(uint32_t, (void *)vt2, 0);
    CALL_THIS(fn2, self + 0x10, temp[0], temp[1], temp[2], temp[3]);

    CALL(RefString_Release, B_obj, 1);
    CALL(RefString_Release, A_obj, 1);

    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xd0) = 0xffffffffu;
    FIELD(uint32_t, self, 0xd4) = 0xffffffffu;
    FIELD(uint32_t, self, 0xd8) = 0xffffffffu;

    {
        uint32_t qp = FIELD(uint32_t, self, 0x18);
        int32_t v = FIELD(int32_t, (void *)qp, 0xc);
        int32_t neg = (int32_t)(0u - (uint32_t)v);
        FIELD(int32_t, self, 0xcc) = neg % 1000;
    }

    CALL(Client_InitIdentity, self);

    if (CALL(sub_4834c0) != 0) {
        const char *path = (const char *)String_Empty;
        uint32_t g = GAME_VAR(uint32_t, 0x5f3248);
        uint32_t p2 = FIELD(uint32_t, (void *)g, 0x7c);
        if (p2 != 0) path = (const char *)p2;

        uint32_t C_obj[4] = {0, 0, 0, 0};
        ((uint8_t *)C_obj)[0] = alloc2;
        CALL(RefString_Release, C_obj, 0);

        uint32_t len = 0;
        while (path[len] != '\0') len++;

        uint32_t reserved = CALL(StrBuf_Reserve, C_obj, len, 1);
        if ((reserved & 0xffu) != 0) {
            uint8_t *dst = (uint8_t *)FIELD(uint32_t, C_obj, 4);
            for (uint32_t i = 0; i < len; i++) dst[i] = (uint8_t)path[i];
            CALL(sub_402960, C_obj, len);
        }

        uint32_t dat1 = GAME_VAR(uint32_t, String_NoPosition);
        uint8_t slash = 0x2f;
        uint32_t idx = CALL(String_RFind, C_obj, &slash, dat1, 1);
        uint32_t dat2 = GAME_VAR(uint32_t, String_NoPosition);
        if (idx != dat2) {
            uint32_t D_obj[4] = {0, 0, 0, 0};
            uint32_t subres = CALL(String_Substr, C_obj, D_obj, idx + 1, dat2);
            uint32_t dat3 = GAME_VAR(uint32_t, String_NoPosition);
            CALL(String_AssignSub, self + 0xa8, subres, 0, dat3);
            CALL(RefString_Release, D_obj, 1);
        }
        CALL(RefString_Release, C_obj, 1);
    }

    {
        uint32_t qp = FIELD(uint32_t, self, 0x18);
        int32_t x = FIELD(int32_t, (void *)qp, 0x24);
        int32_t y = FIELD(int32_t, (void *)qp, 0x2c);
        int32_t q1 = x / 1000;
        int32_t r1 = x % 1000;
        int32_t sum = (int32_t)((uint32_t)x + (uint32_t)y);
        int32_t q2 = sum / 1000;
        int32_t r2 = sum % 1000;
        FIELD(int32_t, self, 0xdc) = q1;
        FIELD(int32_t, self, 0xe0) = r1;
        FIELD(int32_t, self, 0xe4) = q2;
        FIELD(int32_t, self, 0xe8) = r2;
    }
    FIELD(uint32_t, self, 0xec) = 0xff;

    CALL(sub_44e420, self + 0xdc, self + 0xa8);
    return CALL(Sound_Play, 0x20000003, 0xf);
}
