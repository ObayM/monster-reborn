#include "../decomp.h"

/* destructor: drops three shared refs, tears down sub-objects, then resets the base vtable */
static void SharedRef_Drop_485020(uint32_t *p, uint32_t vt) {
    uint32_t n;
    p[0] = vt;
    n = p[2];
    if (n != 0) {
        if (n == (uint32_t)p) {
            uint32_t obj = p[1];
            if (obj != 0) {
                CALL_THIS(*(uint32_t *)*(uint32_t *)obj, obj, 1);
            }
        } else {
            ((uint32_t *)n)[3] = p[3];
            ((uint32_t *)p[3])[2] = p[2];
        }
        p[3] = 0;
        p[2] = 0;
    }
    p[1] = 0;
    p[0] = 0x5da448;
}

GAME_FN(0x485020, THISCALL, void, sub_485020, (uint32_t *self)) {
    uint32_t *esi;
    uint32_t *edi;
    uint32_t *local;

    SharedRef_Drop_485020(self + 0x3c, STR(0x5dbc78, " bH"));
    SharedRef_Drop_485020(self + 0x38, STR(0x5dbd18, "@bH"));
    SharedRef_Drop_485020(self + 0x34, 0x5db048);

    edi = self + 0xb;
    esi = edi + 6;
    CALL(RefString_Release, (uint32_t)(esi + 0x1f), 1);
    esi[0] = 0x5da4b0;
    CALL(sub_40ee40, (uint32_t)esi);
    CALL(OwnVec_Clear, (uint32_t)(esi + 0x17));
    CALL(sub_549630, (uint32_t)esi);
    CALL(sub_45cfe0, (uint32_t)edi);

    esi = self + 6;
    esi[0] = 0x5da604;
    {
        uint32_t *tmp = esi;
        local = tmp;
        CALL(sub_412a10, 0x5f3328, (uint32_t)&local);
    }
    if (esi != 0) {
        esi = esi + 1;
    } else {
        esi = 0;
    }
    CALL_THIS(AT_Array_DestroyRange, (uint32_t)esi, esi[1], esi[2]);
    CALL(sub_54a2d0, esi[1]);
    esi[1] = 0;
    esi[2] = 0;
    esi[3] = 0;
    self[0] = 0x5db258;
}
