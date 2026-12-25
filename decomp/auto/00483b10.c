#include "../decomp.h"

/* constructor for a duel-effect object (duelend.txt); builds a string via vtable[0] of its sub-object at +0x18 */
GAME_FN(0x483b10, THISCALL, uint32_t, DuelEndBanner_Construct, (uint8_t *self)) {
    uint8_t a12 = ORIG_STACK(uint8_t, 0x12);
    uint8_t a13 = ORIG_STACK(uint8_t, 0x13);
    uint32_t str1[4];
    uint32_t str2[4];
    uint32_t t3[4];
    uint8_t *esi = self + 0x18;
    uint32_t s1, s2, p, vt;

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x14) = 0;
    CALL(AssetList_Construct, esi);
    FIELD(uint32_t, esi, 0) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, esi + 0x5c);
    FIELD(uint32_t, esi, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, esi, 0x6c) = 0;
    FIELD(uint32_t, esi, 0x78) = 0;
    FIELD(uint32_t, esi, 0x74) = 0;
    FIELD(uint32_t, esi, 0x70) = 0;
    FIELD(uint8_t, esi, 0x7c) = a12;
    CALL(String_Tidy, esi + 0x7c, 0);
    FIELD(uint32_t, esi, 0) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(DuelEndBanner_Vtable);
    s1 = CALL(String_Construct, (uint32_t)(uintptr_t)str1, (const char *)STR(0x5ebd80, "duel/effect/duelend.txt"), (uint32_t)(uintptr_t)&a12);
    s2 = CALL(String_Construct, (uint32_t)(uintptr_t)str2, (const char *)STR(0x5eb5e0, "Mege/y/"), (uint32_t)(uintptr_t)&a13);
    CALL(String_Concat, (uint32_t)(uintptr_t)t3, s2, s1);
    vt = FIELD(uint32_t, esi, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), esi, t3[0], t3[1], t3[2], t3[3]);
    CALL(String_Tidy, (uint32_t)(uintptr_t)str2, 1);
    p = str1[1];
    if (p != 0) {
        uint8_t c = FIELD(uint8_t, p, -1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            FIELD(uint8_t, p, -1) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xc) = 0xffffffff;
    return (uint32_t)(uintptr_t)self;
}
