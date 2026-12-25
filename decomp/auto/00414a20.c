#include "../decomp.h"

/* constructor for a bust-up summon object; loads resource strings, initializes subobjects, and registers with global DuelTransition_Instance */
GAME_FN(0x414a20, THISCALL, uint32_t, BustUpSummon_Construct, (uint8_t *self, uint32_t mode)) {
    uint8_t *esi;
    uint8_t *p;
    uint8_t *q;
    const char *path;
    uint32_t vtbl;
    uint32_t uVar2;
    uint32_t uVar3;
    uint32_t strPath[4];
    uint32_t strMege[4];
    uint32_t tmp[4];
    uint8_t alloc1;
    uint8_t alloc2;
    int32_t i;
    uint32_t count;

    CALL(ScreenObject_Construct, self, 2);

    esi = self + 0x18;
    FIELD(uint32_t, self, 0x14) = 0;

    CALL(ImageList_ConstructBase, esi);
    CALL(Vector_Construct, esi + 0x5c);

    FIELD(uint32_t, esi, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, esi, 0x6c) = 0;
    FIELD(uint32_t, esi, 0x78) = 0;
    FIELD(uint32_t, esi, 0x74) = 0;
    FIELD(uint32_t, esi, 0x70) = 0;

    FIELD(uint8_t, esi, 0x7c) = (uint8_t)mode;
    CALL(String_Tidy, esi + 0x7c, 0);

    FIELD(uint32_t, esi, 0x00) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x00) = ADDR(BustUpSummon_Vtable);

    path = (mode == 0) ? (const char *)STR(0x5eb7ec, "bust_up/summon.txt") : (const char *)STR(0x5eb800, "bust_up/summon2.txt");

    alloc1 = ORIG_STACK(uint8_t, 0x12);
    alloc2 = ORIG_STACK(uint8_t, 0x13);

    uVar2 = CALL(String_Construct, strPath, path, &alloc1);
    uVar3 = CALL(String_Construct, strMege, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc2);

    CALL(String_Concat, tmp, (uint8_t *)uVar3, (uint32_t *)uVar2);

    vtbl = FIELD(uint32_t, esi, 0x00);
    CALL_THIS(((uint32_t *)vtbl)[0], esi, tmp[0], tmp[1], tmp[2], tmp[3]);

    CALL(String_Tidy, strMege, 1);
    CALL(String_Tidy, strPath, 1);

    vtbl = FIELD(uint32_t, esi, 0x00);
    i = 0;
    count = CALL_THIS(((uint32_t *)vtbl)[9], esi);
    if ((int32_t)count > 0) {
        do {
            vtbl = FIELD(uint32_t, esi, 0x00);
            CALL_THIS(((uint32_t *)vtbl)[2], esi, (uint32_t)i, 0xffffffffu);
            vtbl = FIELD(uint32_t, esi, 0x00);
            i++;
            count = CALL_THIS(((uint32_t *)vtbl)[9], esi);
        } while (i < (int32_t)count);
    }

    FIELD(uint32_t, self, 0x10) = mode;

    p = (uint8_t *)DuelTransition_Instance;
    if (p != 0) {
        if (FIELD(uint8_t, p, 4) == 0) {
            FIELD(uint8_t, p, 5) = 1;
            q = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, q, 8) = 6;
            q = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, q, 0x10) = 0x20;
            p = (uint8_t *)DuelTransition_Instance;
        }
        if (p != 0) {
            FIELD(uint32_t, p, 0x28) = (uint32_t)esi;
        }
    }

    CALL(Audio_FadeOutMusic, 0);
    CALL(Sound_Play, 0x2000000bu, 0);

    return (uint32_t)self;
}
