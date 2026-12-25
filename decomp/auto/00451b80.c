#include "../decomp.h"

/* constructor: sets up a duel-end effect object, loads "duel/effect/duelend.txt" with "Mege/y/", then calls Sound_Play */
GAME_FN(0x451b80, THISCALL, uint32_t, DuelEndEffect_Construct, (uint8_t *self, uint32_t a, uint32_t b)) {
    uint8_t *esi;
    uint32_t slot;
    uint32_t objA[4];
    uint32_t objB[4];
    uint32_t tmp[4];
    uint8_t dummy;
    uint32_t rA, rB;
    uint32_t ptr;

    CALL(ScreenObject_Construct, self, 2);
    esi = self + 0x1c;
    FIELD(uint32_t, self, 0x18) = a;
    FIELD(uint32_t, self, 0x10) = b;
    FIELD(uint8_t, self, 0x14) = 1;
    slot = (uint32_t)esi;
    CALL(AssetList_Construct, esi);
    FIELD(uint32_t, esi, 0) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, esi + 0x5c);
    FIELD(uint32_t, esi, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, esi, 0x6c) = 0;
    FIELD(uint32_t, esi, 0x78) = 0;
    FIELD(uint32_t, esi, 0x74) = 0;
    FIELD(uint32_t, esi, 0x70) = 0;
    FIELD(uint8_t, esi, 0x7c) = (uint8_t)a;
    CALL(String_Tidy, esi + 0x7c, 0);
    FIELD(uint32_t, esi, 0) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(DuelEndEffect_Vtable);
    rA = CALL(String_Construct, objA, (uint32_t)(const char *)STR(0x5ebd80, "duel/effect/duelend.txt"), (uint32_t)&slot);
    rB = CALL(String_Construct, objB, (uint32_t)(const char *)STR(0x5eb5e0, "Mege/y/"), (uint32_t)&dummy);
    CALL(String_Concat, tmp, rB, rA);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, esi, 0), 0), esi, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL(String_Tidy, objB, 1);
    ptr = objA[1];
    if (ptr != 0) {
        uint8_t c = FIELD(uint8_t, ptr - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, ptr - 1);
        } else {
            FIELD(uint8_t, ptr - 1, 0) = (uint8_t)(c - 1);
        }
    }
    if (DuelTransition_Instance != 0 && FIELD(uint8_t, DuelTransition_Instance, 4) == 0) {
        FIELD(uint8_t, DuelTransition_Instance, 5) = 1;
        FIELD(uint32_t, DuelTransition_Instance, 8) = 0;
        FIELD(uint32_t, DuelTransition_Instance, 0x10) = 0x20;
    }
    CALL(Sound_Play, (a == 0) ? 0x20000009 : 0x2000000a, 0xf);
    return (uint32_t)self;
}
