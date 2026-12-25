#include "../decomp.h"

/* builds a "Mege/y/" + name string, then sets up the UI object's slots and rect fields */
GAME_FN(0x473000, THISCALL, void, sub_473000, (uint8_t *self, uint32_t a1, char *name, uint32_t a3, uint32_t a4)) {
    uint32_t L[16]; /* mirrors the original stack area S+0x10 .. S+0x4f */
    uint32_t cat[4];
    uint8_t *esi = self + 0x64;
    uint32_t *s1 = &L[10]; /* S+0x38 */
    uint32_t *s2 = &L[6];  /* S+0x28 */
    uint32_t r1, r2, vt, idx;
    uint32_t sel = name ? (uint32_t)(uintptr_t)name : ADDR(String_Empty);

    r1 = CALL(String_Construct, s1, sel, (uint32_t)(uintptr_t)((uint8_t *)L + 2));
    r2 = CALL(String_Construct, s2, STR(0x5eb5e0, "Mege/y/"), (uint32_t)(uintptr_t)((uint8_t *)L + 3));
    CALL(StrCopyAppend_40eed0, cat, r2, r1);

    vt = FIELD(uint32_t, esi, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), esi, cat[0], cat[1], cat[2], cat[3]);

    CALL(RefString_Release, s2, 1);
    CALL(RefString_Release, s1, 1);

    {
        uint8_t *o = (uint8_t *)(uintptr_t)FIELD(uint32_t, esi, 0x50);
        L[1] = 0;
        vt = FIELD(uint32_t, o, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0), o, (uint32_t)(uintptr_t)&L[1]);
    }
    vt = FIELD(uint32_t, esi, 0);
    CALL_THIS(FIELD(uint32_t, vt, 8), esi, L[1], 0xffffffff);
    ((uint32_t *)(uintptr_t)FIELD(uint32_t, esi, 0x28))[L[1]] = 0;
    idx = L[1];
    {
        uint8_t *o = (uint8_t *)(uintptr_t)((uint32_t *)(uintptr_t)FIELD(uint32_t, esi, 0x60))[idx * 2 + 1];
        vt = FIELD(uint32_t, o, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x38), o, (uint32_t)(uintptr_t)&L[4], (uint32_t)(uintptr_t)&L[3]);
    }

    {
        uint8_t *o = (uint8_t *)(uintptr_t)FIELD(uint32_t, esi, 0x50);
        L[1] = 2;
        vt = FIELD(uint32_t, o, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0), o, (uint32_t)(uintptr_t)&L[1]);
    }
    vt = FIELD(uint32_t, esi, 0);
    CALL_THIS(FIELD(uint32_t, vt, 8), esi, L[1], 0xffffffff);
    ((uint32_t *)(uintptr_t)FIELD(uint32_t, esi, 0x28))[L[1]] = 0;
    idx = L[1];
    {
        uint8_t *o = (uint8_t *)(uintptr_t)((uint32_t *)(uintptr_t)FIELD(uint32_t, esi, 0x60))[idx * 2 + 1];
        vt = FIELD(uint32_t, o, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x38), o, (uint32_t)(uintptr_t)&L[5], (uint32_t)(uintptr_t)&L[2]);
    }

    vt = FIELD(uint32_t, self, 0);
    FIELD(uint32_t, self, 0x40) = L[2];
    FIELD(uint32_t, self, 0x44) = L[2];
    FIELD(uint32_t, self, 0x48) = L[3];
    FIELD(uint32_t, self, 0x4c) = 0x4f;
    FIELD(uint32_t, self, 0x60) = 6;
    FIELD(uint8_t, self, 0x50) = 0;
    CALL_THIS(FIELD(uint32_t, vt, 0xc), self, 0, 0);

    if (name) {
        uint8_t c = FIELD(uint8_t, name, -1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)(uintptr_t)(name - 1));
        } else {
            FIELD(uint8_t, name, -1) = (uint8_t)(c - 1);
        }
    }
}
