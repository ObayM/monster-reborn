#include "../decomp.h"

/* destructor that resets vtables and releases owned subobjects */
GAME_FN(0x41c4d0, THISCALL, uint32_t, sub_41c4d0, (uint32_t *self)) {
    uint32_t *edi;
    uint32_t eax;
    uint32_t ecx;

    self[0x9b] = 0x5daa98u;
    edi = self + 0x9c;
    *edi = 0x5daa58u;
    eax = edi[2];
    if (eax != 0) {
        if ((uint32_t *)eax == edi) {
            ecx = edi[1];
            if (ecx != 0) {
                uint32_t *obj = (uint32_t *)ecx;
                CALL_THIS(((uint32_t *)*obj)[9], obj, 1);
            }
        } else {
            uint32_t *p = (uint32_t *)eax;
            uint32_t v = edi[3];
            p[3] = v;
            v = edi[3];
            eax = edi[2];
            ((uint32_t *)v)[2] = eax;
        }
        edi[3] = 0;
        edi[2] = 0;
    }
    edi[1] = 0;
    *edi = 0x5da448u;

    eax = self[0x98];
    edi = self + 0x78;
    if (eax != 0) {
        uint8_t *rc = (uint8_t *)(eax - 1);
        uint8_t c = *rc;
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, rc);
        } else {
            *rc = (uint8_t)(c - 1);
        }
    }
    self[0x98] = 0;
    self[0x99] = 0;
    self[0x9a] = 0;
    *edi = 0x5da4b0u;

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), edi, 0x7fffffffu);
    CALL(Vec_ClearOwned, self + 0x8f);
    CALL(OwnVec_Clear, self + 0x8f);
    CALL(sub_549630, edi);

    self[0] = 0x5da88cu;
    edi = self + 0x37;
    *edi = 0x5da90cu;
    CALL(StrPair_Destroy, self + 0x57);
    CALL(sub_4a9db0, edi);

    edi = self + 0x32;
    CALL(SharedRef_Dtor_41cc90, self + 0x33);
    *edi = 0x5da8dcu;

    edi = self + 0x2e;
    *edi = 0x5da904u;
    CALL(SharedRef_Release, edi);
    *edi = 0x5da448u;
    CALL(RefString_Release, self + 0x2a, 1);

    edi = self + 0x7;
    CALL(RefString_Release, self + 0x26, 1);
    CALL(sub_40eb30, edi);
    CALL(sub_4187f0, self + 0x6);

    return CALL(sub_45cfe0, self);
}
