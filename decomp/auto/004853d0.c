#include "../decomp.h"

/* destructor: tears down all sub-objects in the multi-base class, releases referenced globals, sets final vtable */
GAME_FN(0x4853d0, THISCALL, void, sub_4853d0, (uint8_t *self)) {
    uint32_t eax;
    uint32_t obj, vtbl;
    uint8_t *edi, *ebp;

    FIELD(uint32_t, self, 0x444) = 0x5dbd20;
    eax = FIELD(uint32_t, self, 0x448);
    if (eax != 0 && FIELD(uint8_t, self, 0x44c) != 0) {
        CALL_CDECL(0x54a2d0, eax);
        FIELD(uint8_t, self, 0x44c) = 0;
    }
    FIELD(uint32_t, self, 0x448) = 0;

    edi = self + 0x37c;
    CALL_THIS(0x402850, edi + 0x7c, 1);
    FIELD(uint32_t, edi, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), edi, 0x7fffffff);
    ebp = edi + 0x5c;
    CALL_THIS(0x41cdc0, ebp);
    CALL_THIS(0x41cd70, ebp);
    CALL_THIS(0x549630, edi);
    FIELD(uint32_t, self, 0x370) = 0x5da720;

    eax = GAME_VAR(uint32_t, 0x5f33e8) - 1;
    GAME_VAR(uint32_t, 0x5f33e8) = eax;
    if (eax == 0) {
        obj = GAME_VAR(uint32_t, 0x5f33ec);
        if (obj != 0) {
            vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vtbl + 0x34), (void *)obj, 1);
            GAME_VAR(uint32_t, 0x5f33ec) = 0;
        }
    }

    edi = self + 0x14;
    ebp = edi + 0x26c;
    CALL_THIS(0x40ddb0, ebp + 0x64);
    FIELD(uint32_t, ebp, 0) = 0x5daa98;
    CALL_THIS(0x41cb60, ebp + 0x4);
    ebp = edi + 0x1e0;
    CALL_THIS(0x402850, ebp + 0x7c, 1);
    CALL_THIS(0x40eb30, ebp);
    CALL_THIS(0x41b080, edi);
    FIELD(uint32_t, self, 0x10) = 0x5da888;

    eax = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
    GAME_VAR(uint32_t, 0x5f2ff0) = eax;
    if (eax == 0) {
        obj = GAME_VAR(uint32_t, 0x5f2ff8);
        if (obj != 0) {
            vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vtbl + 0x34), (void *)obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }
        obj = GAME_VAR(uint32_t, 0x5f2ff4);
        if (obj != 0) {
            vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vtbl + 0x34), (void *)obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }

    FIELD(uint32_t, self, 0) = 0x5db258;
}
