#include "../types/surface.h"

static uint32_t CallCdecl10(uint32_t fn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
                            uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9,
                            uint32_t a10) {
    return CALL_CDECL(fn, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

/* both surfaces in the same format: the quads and the blit blocks at +0xc */
static uint32_t CallBlend(uint32_t fn, uint8_t *self, uint8_t *other,
                          uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    return CallCdecl10(fn, a6, (uint32_t)(other + 0xc), a6, (uint32_t)(self + 0xc), a6,
                       a2, a3, a4, a5, a6);
}

/* target format with alpha: the first argument gets the pointer's top byte packed in */
static uint32_t CallBlendPacked(uint32_t fn, uint8_t *self, uint8_t *other,
                                uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    uint32_t block = (uint32_t)(other + 0xc);
    uint32_t first = (block & 0xff000000) | (a6 & 0x00ffffff);
    return CallCdecl10(fn, first, block, a6, (uint32_t)(self + 0xc), a6, a2, a3, a4, a5, a6);
}

/* 24-bit source, 32-bit target: both the first and the third argument get packed */
static uint32_t CallBlendPacked2(uint32_t fn, uint8_t *self, uint8_t *other,
                                 uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    uint32_t block = (uint32_t)(other + 0xc);
    uint32_t first = (block & 0xff000000) | (a6 & 0x00ffffff);
    uint32_t third = (a2 & 0xff000000) | (a6 & 0x00ffffff);
    return CallCdecl10(fn, first, block, third, (uint32_t)(self + 0xc), a6, a2, a3, a4, a5, a6);
}

/* picks the blend routine for the two surfaces' pixel formats and runs it over both quads */
GAME_FN(0x5203c0, THISCALL, uint32_t, Surface_BlitQuad,
        (uint8_t *self, uint8_t *other, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6))
{
    uint32_t formatA, formatB, fn;
    int packed;

    if (CALL(Surface_Lock, self) != 0) {
        return 1;
    }
    if (CALL(Surface_Lock, other) != 0) {
        CALL(Surface_Unlock, self);
        return 1;
    }

    formatA = *(uint32_t *)(self + 0x74);
    formatB = *(uint32_t *)(other + 0x74);

    if (formatA == formatB) {
        switch (formatA) {
        case PIXELS_565:
        case PIXELS_555:
            CallBlend(AT_Poly_0x53cd70, self, other, a2, a3, a4, a5, a6);
            break;
        case PIXELS_RGB24:
            CallBlendPacked2(AT_Poly_0x53da20, self, other, a2, a3, a4, a5, a6);
            break;
        case PIXELS_BGR24:
            CallBlend(AT_Poly_0x53e6c0, self, other, a2, a3, a4, a5, a6);
            break;
        case PIXELS_RGB32:
        case PIXELS_BGR32:
        case PIXELS_RGBA32:
        case PIXELS_BGRA32:
            CallBlend(AT_Poly_0x53f360, self, other, a2, a3, a4, a5, a6);
            break;
        case PIXELS_ALPHA565:
        case PIXELS_ALPHA555:
            CallBlend(AT_Poly_0x540010, self, other, a2, a3, a4, a5, a6);
            break;
        default:
            break;
        }
        CALL(Surface_Unlock, other);
        CALL(Surface_Unlock, self);
        return 0;
    }

    fn = 0;
    packed = 0;

    if (formatA == PIXELS_565) {
        if (formatB == PIXELS_ALPHA565) fn = AT_Poly_0x530ee0;
    } else if (formatA == PIXELS_555) {
        if (formatB == PIXELS_ALPHA555) fn = AT_Poly_0x531ba0;
    } else if (formatA == PIXELS_RGB24) {
        if (formatB == PIXELS_RGBA32) fn = AT_Poly_0x532860;
    } else if (formatA == PIXELS_BGR24) {
        if (formatB == PIXELS_BGRA32) fn = AT_Poly_0x5334f0;
    } else if (formatA == PIXELS_RGB32) {
        if (formatB == PIXELS_RGBA32) fn = AT_Poly_0x534180;
    } else if (formatA == PIXELS_BGR32) {
        if (formatB == PIXELS_BGRA32) fn = AT_Poly_0x534e40;
    }

    if (fn == 0) {
        if (formatB == PIXELS_565) {
            if (formatA == PIXELS_ALPHA565) fn = AT_Poly_0x535b00;
        } else if (formatB == PIXELS_555) {
            if (formatA == PIXELS_ALPHA555) fn = AT_Poly_0x535b00;
        }
    }

    if (fn == 0) {
        if (formatA == PIXELS_RGBA32) {
            if (formatB == PIXELS_RGB24) fn = AT_Poly_0x5367b0;
            else if (formatB == PIXELS_BGR24) fn = AT_Poly_0x537460;
            else if (formatB == PIXELS_RGB32) fn = AT_Poly_0x538110;
            else if (formatB == PIXELS_BGR32) fn = AT_Poly_0x538dd0;
        } else if (formatA == PIXELS_BGRA32) {
            if (formatB == PIXELS_RGB24) {
                fn = AT_Poly_0x539a90;
                packed = 1;
            } else if (formatB == PIXELS_BGR24) {
                fn = AT_Poly_0x53a740;
                packed = 1;
            } else if (formatB == PIXELS_RGB32) {
                fn = AT_Poly_0x53b3f0;
            } else if (formatB == PIXELS_BGR32) {
                fn = AT_Poly_0x53c0b0;
            }
        }
    }

    if (fn == 0) {
        CALL(Surface_Unlock, other);
        CALL(Surface_Unlock, self);
        return 2;
    }

    if (packed) {
        CallBlendPacked(fn, self, other, a2, a3, a4, a5, a6);
    } else {
        CallBlend(fn, self, other, a2, a3, a4, a5, a6);
    }

    CALL(Surface_Unlock, other);
    CALL(Surface_Unlock, self);
    return 0;
}
