#include "../decomp.h"

/* constructs the main object and its embedded container, then initializes a global mode */
GAME_FN(0x417a50, THISCALL, uint32_t, GameObj_Construct_417a50, (void *self_))
{
    uint8_t *self = (uint8_t *)self_;
    uint8_t *sub;
    uint8_t strTitle[16];
    uint8_t strMege[16];
    uint32_t tmp[4];
    uint8_t *titleRet;
    uint8_t *megeRet;
    uint8_t allocTitleByte;
    uint8_t allocMegeByte;
    uint8_t *vt;
    uint32_t fn;
    int32_t n;
    int32_t i;
    uint8_t *gp;

    CALL_THIS(0x45cf80, self, 2);
    sub = self + 0x14;
    FIELD(uint32_t, self, 0x10) = 0;

    CALL_THIS(0x549520, sub);
    FIELD(uint32_t, sub, 0) = 0x5da504;

    CALL_THIS(0x44c710, sub + 0x5c);
    FIELD(uint32_t, sub, 0) = 0x5da4b0;
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;

    allocTitleByte = ORIG_STACK(uint8_t, 0x12);
    FIELD(uint8_t, sub, 0x7c) = allocTitleByte;
    CALL_THIS(0x402850, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = 0x5da45c;

    FIELD(uint32_t, self, 0) = 0x5da858;
    titleRet = (uint8_t *)CALL_THIS(0x40e960, strTitle, (const char *)0x5eb860, &allocTitleByte);

    allocMegeByte = ORIG_STACK(uint8_t, 0x13);
    megeRet = (uint8_t *)CALL_THIS(0x40e960, strMege, (const char *)0x5eb5e0, &allocMegeByte);

    CALL_CDECL(0x40eed0, (uint8_t *)tmp, megeRet, titleRet);

    vt = (uint8_t *)FIELD(uint32_t, sub, 0);
    fn = FIELD(uint32_t, vt, 0);
    CALL_THIS(fn, sub, tmp[0], tmp[1], tmp[2], tmp[3]);

    CALL_THIS(0x402850, strMege, 1);
    CALL_THIS(0x402850, strTitle, 1);

    vt = (uint8_t *)FIELD(uint32_t, sub, 0);
    fn = FIELD(uint32_t, vt, 0x24);
    n = (int32_t)CALL_THIS(fn, sub);
    if (n > 0) {
        i = 0;
        do {
            vt = (uint8_t *)FIELD(uint32_t, sub, 0);
            fn = FIELD(uint32_t, vt, 0x08);
            CALL_THIS(fn, sub, i, 0xffffffffu);

            vt = (uint8_t *)FIELD(uint32_t, sub, 0);
            fn = FIELD(uint32_t, vt, 0x24);
            i = i + 1;
            n = (int32_t)CALL_THIS(fn, sub);
        } while (i < n);
    }

    gp = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
    if (gp != 0 && FIELD(uint8_t, gp, 4) == 0) {
        FIELD(uint8_t, gp, 5) = 1;
        gp = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
        FIELD(uint32_t, gp, 0x08) = 3;
        gp = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
        FIELD(uint32_t, gp, 0x10) = 0x20;
    }

    return (uint32_t)self;
}
