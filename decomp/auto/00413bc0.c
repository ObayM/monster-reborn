#include "../decomp.h"

/* constructor for a duel-screen object: sets up sub-objects, loads the number font once, then runs its setup virtuals */
GAME_FN(0x413bc0, THISCALL, uint8_t *, AttackDisplay_Construct, (uint8_t *self)) {
    uint8_t alloc_11 = ORIG_STACK(uint8_t, 0x11);
    uint8_t alloc_12 = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc_13 = ORIG_STACK(uint8_t, 0x13);
    uint32_t strAttack[4] = {0};
    uint32_t strMege[4] = {0};
    uint32_t arg[4] = {0};
    uint8_t *esi = self + 0x38;
    uint32_t cnt, p, c, a, b;
    int32_t i;

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x10) = 0;
    CALL(AssetList_Construct, esi);
    FIELD(uint32_t, esi, 0) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, esi + 0x5c);
    FIELD(uint32_t, esi, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, esi, 0x6c) = 0;
    FIELD(uint32_t, esi, 0x78) = 0;
    FIELD(uint32_t, esi, 0x74) = 0;
    FIELD(uint32_t, esi, 0x70) = 0;
    FIELD(uint8_t, esi, 0x7c) = alloc_11;
    CALL(String_Tidy, esi + 0x7c, 0);
    FIELD(uint32_t, esi, 0) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0xc4) = ADDR(NumberFont_Vtable);

    cnt = NumberFont_Users;
    NumberFont_Users = cnt + 1;
    if (cnt == 0) {
        uint8_t *obj = (uint8_t *)CALL(Mem_Alloc, 0x8c);
        if (obj != NULL) {
            CALL(ImageList_Construct, obj);
            CALL(Vector_ConstructWithAlloc, obj + 0x7c, &alloc_11);
            FIELD(uint32_t, obj, 0) = ADDR(Layout_Vtable);
        }
        NumberFont_Pictures = (Layout *)((uint32_t)obj);
        CALL(ImageList_LoadGameFile, obj, (const char *)STR(0x5eb7d4, "duel/font/number.txt"));
    }

    FIELD(uint32_t, self, 0xc8) = 0;
    FIELD(uint32_t, self, 0xcc) = 10;
    FIELD(uint32_t, self, 0) = ADDR(AttackDisplay_Vtable);
    FIELD(uint32_t, self, 0xc) = 0x108;
    AttackDisplay_Instance = (AttackDisplay *)((uint32_t)self);

    b = CALL(String_Construct, strAttack, (const char *)STR(0x5eb7bc, "duel/effect/attack.txt"), &alloc_12);
    a = CALL(String_Construct, strMege, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc_13);
    CALL(String_Concat, arg, a, b);

    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, esi, 0), 0), esi, arg[0], arg[1], arg[2], arg[3]);

    p = strMege[1];
    if (p != 0) {
        c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    p = strAttack[1];
    strMege[1] = 0;
    strMege[2] = 0;
    strMege[3] = 0;
    if (p != 0) {
        c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }

    i = 0;
    do {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, esi, 0), 8), esi, (uint32_t)i, 0xffffffff);
        i++;
    } while (i < 3);

    return self;
}
