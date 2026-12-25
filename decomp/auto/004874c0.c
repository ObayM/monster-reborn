#include "../decomp.h"

/* constructs a fusion effect object: base sub-objects, card-derived values, and effect name strings */
GAME_FN(0x4874c0, THISCALL, uint32_t, FusionMark_Construct, (uint8_t *self, uint16_t *card, uint32_t flags)) {
    uint8_t *edi;
    uint32_t str1[4] = {0, 0, 0, 0};
    uint32_t str2[4] = {0, 0, 0, 0};
    uint32_t tmp[4] = {0, 0, 0, 0};
    uint32_t slot1, slot2;
    uint32_t str1p, str2p;
    uint16_t w;

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x00) = ADDR(PlaceMark_BaseVtable);
    edi = self + 0x24;
    FIELD(uint8_t, self, 0x10) = (uint8_t)flags;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    slot1 = (uint32_t)(uintptr_t)edi;
    CALL(ImageList_ConstructBase, edi);
    CALL(Vector_Construct, edi + 0x5c);
    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;
    FIELD(uint8_t, edi, 0x7c) = (uint8_t)(uintptr_t)edi;
    CALL(String_Tidy, edi + 0x7c, 0);
    FIELD(uint32_t, edi, 0x00) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x00) = ADDR(FusionMark_Vtable);

    w = FIELD(uint16_t, card, 0);
    if ((w & 0x3e) == 0x16)
        FIELD(uint32_t, self, 0x0c) = (((uint32_t)(w >> 6) & 0xff) << 4) + 0x201;
    else
        FIELD(uint32_t, self, 0x0c) = 0x110;
    w = FIELD(uint16_t, card, 0);
    FIELD(uint16_t, self, 0x1c) = w;
    w = FIELD(uint16_t, card, 0);
    FIELD(uint32_t, self, 0x20) = CALL(CardViews_Get, (uint32_t)(w & 1), (uint32_t)((w >> 1) & 0x1f), (uint32_t)((w >> 6) & 0xff));

    slot2 = (uint32_t)(uintptr_t)card;
    str1p = CALL(String_Construct, str1, (const char *)STR(0x5ebd98, "duel/effect/fusion.txt"), &slot1);
    str2p = CALL(String_Construct, str2, (const char *)STR(0x5eb5e0, "Mege/y/"), &slot2);
    CALL(String_Concat, tmp, str2p, str1p);
    {
        uint32_t *vt = (uint32_t *)(uintptr_t)FIELD(uint32_t, edi, 0x00);
        CALL_THIS(vt[0], edi, tmp[0], tmp[1], tmp[2], tmp[3]);
    }
    CALL(String_Tidy, str2, 1);

    {
        uint32_t p = str1[1];
        if (p != 0) {
            uint8_t *rc = (uint8_t *)(uintptr_t)(p - 1);
            uint8_t c = *rc;
            if (c == 0 || c == 0xff)
                CALL(Mem_Free, rc);
            else
                *rc = (uint8_t)(c - 1);
        }
    }

    FIELD(uint8_t, self, 0x04) = (FIELD(uint32_t, self, 0x20) != 0) ? 1 : 0;
    return (uint32_t)(uintptr_t)self;
}
