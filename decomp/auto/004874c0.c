#include "../decomp.h"

/* constructs a fusion effect object: base sub-objects, card-derived values, and effect name strings */
GAME_FN(0x4874c0, THISCALL, uint32_t, FusionMark_Construct, (uint8_t *self, uint16_t *card, uint32_t flags)) {
    uint8_t *pictures;
    uint32_t fusion_name[4] = {0, 0, 0, 0};
    uint32_t prefix_name[4] = {0, 0, 0, 0};
    uint32_t full_name[4] = {0, 0, 0, 0};
    uint32_t pictures_alloc, card_alloc;
    uint32_t fusion_str, prefix_str;
    uint16_t spot;

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x00) = ADDR(PlaceMark_BaseVtable);
    pictures = self + 0x24;
    FIELD(uint8_t, self, 0x10) = (uint8_t)flags;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    pictures_alloc = (uint32_t)(uintptr_t)pictures;
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, pictures + 0x5c);
    FIELD(uint32_t, pictures, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, pictures, 0x6c) = 0;
    FIELD(uint32_t, pictures, 0x78) = 0;
    FIELD(uint32_t, pictures, 0x74) = 0;
    FIELD(uint32_t, pictures, 0x70) = 0;
    FIELD(uint8_t, pictures, 0x7c) = (uint8_t)(uintptr_t)pictures;
    CALL(String_Tidy, pictures + 0x7c, 0);
    FIELD(uint32_t, pictures, 0x00) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x00) = ADDR(FusionMark_Vtable);

    spot = FIELD(uint16_t, card, 0);
    if ((spot & 0x3e) == 0x16)
        FIELD(uint32_t, self, 0x0c) = (((uint32_t)(spot >> 6) & 0xff) << 4) + 0x201;
    else
        FIELD(uint32_t, self, 0x0c) = 0x110;
    spot = FIELD(uint16_t, card, 0);
    FIELD(uint16_t, self, 0x1c) = spot;
    spot = FIELD(uint16_t, card, 0);
    FIELD(uint32_t, self, 0x20) = CALL(CardViews_Get, (uint32_t)(spot & 1), (uint32_t)((spot >> 1) & 0x1f), (uint32_t)((spot >> 6) & 0xff));

    card_alloc = (uint32_t)(uintptr_t)card;
    fusion_str = CALL(String_Construct, fusion_name, (const char *)STR(0x5ebd98, "duel/effect/fusion.txt"), &pictures_alloc);
    prefix_str = CALL(String_Construct, prefix_name, (const char *)STR(0x5eb5e0, "Mege/y/"), &card_alloc);
    CALL(String_Concat, full_name, prefix_str, fusion_str);
    {
        uint32_t *vtbl = (uint32_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x00);
        CALL_THIS(vtbl[0], pictures, full_name[0], full_name[1], full_name[2], full_name[3]);
    }
    CALL(String_Tidy, prefix_name, 1);

    {
        uint32_t text = fusion_name[1];
        if (text != 0) {
            uint8_t *users = (uint8_t *)(uintptr_t)(text - 1);
            uint8_t count = *users;
            if (count == 0 || count == 0xff)
                CALL(Mem_Free, users);
            else
                *users = (uint8_t)(count - 1);
        }
    }

    FIELD(uint8_t, self, 0x04) = (FIELD(uint32_t, self, 0x20) != 0) ? 1 : 0;
    return (uint32_t)(uintptr_t)self;
}
