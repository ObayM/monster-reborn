#include "../decomp.h"

/* tears down embedded subobjects, releases shared references, and resets vtables */
GAME_FN(0x442860, THISCALL, uint32_t, sub_442860, (uint8_t *self)) {
    uint32_t eax;
    uint32_t ecx;
    uint8_t *esi;
    uint32_t vtable;
    uint32_t fn;
    uint32_t prev;
    uint32_t prev2;
    uint32_t next2;
    uint8_t *ref;
    uint8_t al;

    FIELD(uint32_t, self, 0x178) = 0x5da9f0;
    eax = FIELD(uint32_t, self, 0x180);
    if (eax != 0) {
        if (eax == (uint32_t)(uintptr_t)(self + 0x178)) {
            ecx = FIELD(uint32_t, self, 0x17c);
            if (ecx != 0) {
                vtable = FIELD(uint32_t, (void *)(uintptr_t)ecx, 0);
                fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0);
                CALL_THIS(fn, (void *)(uintptr_t)ecx, 1);
            }
        } else {
            prev = FIELD(uint32_t, self, 0x184);
            FIELD(uint32_t, (void *)(uintptr_t)eax, 0xc) = prev;
            prev2 = FIELD(uint32_t, self, 0x184);
            next2 = FIELD(uint32_t, self, 0x180);
            FIELD(uint32_t, (void *)(uintptr_t)prev2, 0x8) = next2;
        }
        FIELD(uint32_t, self, 0x184) = 0;
        FIELD(uint32_t, self, 0x180) = 0;
    }
    FIELD(uint32_t, self, 0x17c) = 0;
    FIELD(uint32_t, self, 0x178) = 0x5da448;

    esi = self + 0xe8;
    FIELD(uint32_t, self, 0x174) = 0x5da8dc;
    eax = FIELD(uint32_t, self, 0x168);
    if (eax != 0) {
        ref = (uint8_t *)(uintptr_t)(eax - 1);
        al = *ref;
        if (al == 0 || al == 0xff) {
            CALL_CDECL(0x54a2d0, ref);
        } else {
            *ref = (uint8_t)(al - 1);
        }
    }
    FIELD(uint32_t, self, 0x168) = 0;
    FIELD(uint32_t, self, 0x16c) = 0;
    FIELD(uint32_t, self, 0x170) = 0;

    FIELD(uint32_t, self, 0xe8) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (void *)esi, 0x7fffffff);

    CALL_THIS(0x41cdc0, (void *)(self + 0x144));
    CALL_THIS(0x41cd70, (void *)(self + 0x144));
    CALL_THIS(0x549630, (void *)esi);

    CALL_THIS(0x402850, (void *)(self + 0xd8), 1);
    FIELD(uint32_t, self, 0x5c) = 0x5da4b0;
    CALL_THIS(0x40ee40, (void *)(self + 0x5c));
    CALL_THIS(0x41cd70, (void *)(self + 0xb8));
    CALL_THIS(0x549630, (void *)(self + 0x5c));

    FIELD(uint32_t, self, 0x4c) = 0x5da9f0;
    CALL_THIS(0x443050, (void *)(self + 0x4c));
    FIELD(uint32_t, self, 0x4c) = 0x5da448;
    FIELD(uint32_t, self, 0x48) = 0x5da8dc;
    CALL_THIS(0x402850, (void *)(self + 0x34), 1);

    FIELD(uint32_t, self, 0x0) = 0x5dac44;
    return CALL_THIS(0x45cfe0, self);
}
