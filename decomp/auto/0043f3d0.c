#include "../decomp.h"

GAME_FN(0x43f3d0, THISCALL, uint32_t, sub_43f3d0, (uint32_t self)) {
    uint32_t esi = self + 0x5c;
    uint32_t ebp;

    CALL_THIS(0x402850, esi + 0x7c, 1);
    *(uint32_t *)esi = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), esi, 0x7fffffff);
    ebp = esi + 0x5c;
    CALL_THIS(0x41cdc0, ebp);
    CALL_THIS(0x41cd70, ebp);
    CALL_THIS(0x549630, esi);

    ebp = self + 0x48;
    esi = ebp + 4;
    *(uint32_t *)esi = 0x5da9f0;
    CALL_THIS(0x443050, esi);
    *(uint32_t *)esi = 0x5da448;
    *(uint32_t *)ebp = 0x5da8dc;

    {
        uint32_t p = *(uint32_t *)(self + 0x38);
        if (p != 0) {
            uint8_t *base = (uint8_t *)(p - 1);
            uint8_t c = *base;
            if (c == 0 || c == 0xff) {
                CALL_CDECL(0x54a2d0, (uint32_t)base);
            } else {
                *base = (uint8_t)(c - 1);
            }
        }
    }
    *(uint32_t *)(self + 0x38) = 0;
    *(uint32_t *)(self + 0x3c) = 0;
    *(uint32_t *)(self + 0x40) = 0;
    *(uint32_t *)self = 0x5dac44;
    return CALL_THIS(0x45cfe0, self);
}
