#include "../decomp.h"

/* constructor for a duel effect object: sets up sub-objects, builds a path string, calls virtual loader, fills 8 random ring points */
GAME_FN(0x44efd0, THISCALL, uint8_t *, SetEffect_Construct, (uint8_t *self, uint32_t param_2, uint16_t *param_3)) {
    uint8_t tmp = 0;
    uint32_t C[4];
    uint8_t *edi = self + 0x20;
    uint8_t *ebp = self + 0xac;

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x10) = 0;
    CALL(ImageList_ConstructBase, edi);
    CALL(Vector_Construct, edi + 0x5c);
    FIELD(uint32_t, edi, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;
    CALL(Vector_ConstructWithAlloc, edi + 0x7c, &tmp);
    FIELD(uint32_t, edi, 0) = ADDR(Layout_Vtable);
    CALL(CardArt_ConstructBase, ebp);
    FIELD(uint32_t, ebp, 4) = 0xffffffff;
    CALL(SharedRef_InitCardPicture, ebp + 0x8, 0, 0);
    CALL(SharedRef_InitCardPicture, ebp + 0x18, 0, 0);
    CALL(SharedRef_InitCardPicture, ebp + 0x28, 0, 0);
    CALL(SharedRef_InitCardPicture, ebp + 0x38, 0, 0);
    CALL(SharedRef_InitCardPicture, ebp + 0x48, 0, 0);

    FIELD(uint32_t, self, 0) = ADDR(SetEffect_Vtable);
    FIELD(uint32_t, self, 0xc) = 0x110;
    uint16_t *card = param_3;   /* &param_3 goes to 40e960 below, which may write it */
    uint32_t v = *card;
    uint64_t r = CALL64(Place_GetScreenPos, v & 1, (v >> 1) & 0x1f, (v >> 6) & 0xff);
    FIELD(uint32_t, self, 0x14) = (uint32_t)r;
    FIELD(uint32_t, self, 0x18) = (uint32_t)(r >> 32);
    FIELD(uint16_t, self, 0x1c) = *card;
    uint32_t t = CALL(Card_IsMonster, param_2);
    FIELD(uint8_t, self, 0x1e) = (t != 0);

    uint8_t strA[16], strB[16];
    uint32_t a = CALL(String_Construct, strA, (const char *)STR(0x5ebccc, "duel/effect/set.txt"), &param_3);
    uint32_t b = CALL(String_Construct, strB, (const char *)STR(0x5eb5e0, "Mege/y/"), &tmp);
    CALL(String_Concat, C, b, a);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 0), edi, C[0], C[1], C[2], C[3]);
    CALL(String_Tidy, strB, 1);
    CALL(String_Tidy, strA, 1);

    uint32_t m = (*card & 0x8000) ? 0xffffffffu : 0;
    CALL(CardArt_SetCard, ebp, m & param_2);

    int32_t i = 0;
    uint8_t *p = self + 0x108;
    do {
        uint32_t rnd = CALL(Random_Next, ADDR(Rand_Twister));
        int32_t n = (int32_t)((rnd & 0x1f) + 0x10);
        int32_t base = FIELD(int32_t, self, 0x14);
        p += 8;
        int32_t idx = (i + ((i >> 31) & 7)) >> 3;
        i += 0x200;
        int32_t t1 = GAME_VAR(int32_t, ADDR(Math_Cosines) + 4 * (idx & 0x1ff));
        int32_t t2 = GAME_VAR(int32_t, ADDR(Math_Cosines) + 4 * ((idx - 0x80) & 0x1ff));
        int32_t x = (int32_t)((uint32_t)t1 * (uint32_t)n) >> 16;
        FIELD(int32_t, p, -0xc) = x + base;
        int32_t base2 = FIELD(int32_t, self, 0x18);
        int32_t y = (int32_t)((uint32_t)t2 * (uint32_t)n) >> 16;
        FIELD(int32_t, p, -8) = y + base2;
    } while (i < 0x1000);
    return self;
}
