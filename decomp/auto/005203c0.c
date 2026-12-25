#include "../decomp.h"


static uint32_t CallCdecl10(uint32_t fn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
                            uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9,
                            uint32_t a10) {
    return CALL_CDECL(fn, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

static uint32_t CallTypeA(uint32_t fn, uint8_t *self, uint8_t *other,
                          uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    return CallCdecl10(fn, a6, (uint32_t)(other + 0xc), a6, (uint32_t)(self + 0xc), a6,
                       a2, a3, a4, a5, a6);
}

static uint32_t CallTypeS3(uint32_t fn, uint8_t *self, uint8_t *other,
                           uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    uint32_t o = (uint32_t)(other + 0xc);
    uint32_t p1 = (o & 0xFF000000u) | (a6 & 0x00FFFFFFu);
    return CallCdecl10(fn, p1, o, a6, (uint32_t)(self + 0xc), a6, a2, a3, a4, a5, a6);
}

static uint32_t CallTypeDbl(uint32_t fn, uint8_t *self, uint8_t *other,
                            uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    uint32_t o = (uint32_t)(other + 0xc);
    uint32_t p1 = (o & 0xFF000000u) | (a6 & 0x00FFFFFFu);
    uint32_t p3 = (a2 & 0xFF000000u) | (a6 & 0x00FFFFFFu);
    return CallCdecl10(fn, p1, o, p3, (uint32_t)(self + 0xc), a6, a2, a3, a4, a5, a6);
}

/* dispatches a type-pair-specific blend routine over two objects and releases them */
GAME_FN(0x5203c0, THISCALL, uint32_t, Surface_BlitQuad, (uint8_t *self, uint8_t *other, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    uint32_t typeA, typeB, fn;
    int mode;

    if (CALL(Surface_Lock, self) != 0) {
        return 1;
    }
    if (CALL(Surface_Lock, other) != 0) {
        CALL(Surface_Unlock, self);
        return 1;
    }

    typeA = *(uint32_t *)(self + 0x74);
    typeB = *(uint32_t *)(other + 0x74);

    if (typeA == typeB) {
        switch (typeA) {
        case 3:
        case 4:
            CallTypeA(AT_Poly_0x53cd70, self, other, a2, a3, a4, a5, a6);
            break;
        case 5:
            CallTypeDbl(AT_Poly_0x53da20, self, other, a2, a3, a4, a5, a6);
            break;
        case 6:
            CallTypeA(AT_Poly_0x53e6c0, self, other, a2, a3, a4, a5, a6);
            break;
        case 7:
        case 8:
        case 12:
        case 13:
            CallTypeA(AT_Poly_0x53f360, self, other, a2, a3, a4, a5, a6);
            break;
        case 10:
        case 11:
            CallTypeA(AT_Poly_0x540010, self, other, a2, a3, a4, a5, a6);
            break;
        default:
            break;
        }
        CALL(Surface_Unlock, other);
        CALL(Surface_Unlock, self);
        return 0;
    }

    fn = 0;
    mode = 0;

    if (typeA == 3) {
        if (typeB == 10) fn = AT_Poly_0x530ee0;
    } else if (typeA == 4) {
        if (typeB == 11) fn = AT_Poly_0x531ba0;
    } else if (typeA == 5) {
        if (typeB == 12) fn = AT_Poly_0x532860;
    } else if (typeA == 6) {
        if (typeB == 13) fn = AT_Poly_0x5334f0;
    } else if (typeA == 7) {
        if (typeB == 12) fn = AT_Poly_0x534180;
    } else if (typeA == 8) {
        if (typeB == 13) fn = AT_Poly_0x534e40;
    }

    if (fn == 0) {
        if (typeB == 3) {
            if (typeA == 10) fn = AT_Poly_0x535b00;
        } else if (typeB == 4) {
            if (typeA == 11) fn = AT_Poly_0x535b00;
        }
    }

    if (fn == 0) {
        if (typeA == 12) {
            if (typeB == 5) fn = AT_Poly_0x5367b0;
            else if (typeB == 6) fn = AT_Poly_0x537460;
            else if (typeB == 7) fn = AT_Poly_0x538110;
            else if (typeB == 8) fn = AT_Poly_0x538dd0;
        } else if (typeA == 13) {
            if (typeB == 5) {
                fn = AT_Poly_0x539a90;
                mode = 1;
            } else if (typeB == 6) {
                fn = AT_Poly_0x53a740;
                mode = 1;
            } else if (typeB == 7) {
                fn = AT_Poly_0x53b3f0;
            } else if (typeB == 8) {
                fn = AT_Poly_0x53c0b0;
            }
        }
    }

    if (fn == 0) {
        CALL(Surface_Unlock, other);
        CALL(Surface_Unlock, self);
        return 2;
    }

    if (mode == 1) {
        CallTypeS3(fn, self, other, a2, a3, a4, a5, a6);
    } else {
        CallTypeA(fn, self, other, a2, a3, a4, a5, a6);
    }

    CALL(Surface_Unlock, other);
    CALL(Surface_Unlock, self);
    return 0;
}
