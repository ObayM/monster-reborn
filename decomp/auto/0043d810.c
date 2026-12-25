#include "../types/image_list.h"

/* sets up a banished-card effect, loading the shared card art lists on first use */
GAME_FN(0x43d810, THISCALL, uint32_t, BanishEffect_Construct, (uint8_t *self, uint32_t card, uint16_t *spot)) {
    uint32_t list_name[4];
    uint32_t exclusion_name[4];
    uint32_t folder_name[4];
    uint8_t alloc_bytes[4];
    uint32_t card_slot;
    uint32_t spot_slot;
    uint32_t previous_users;
    uint32_t full_list;
    uint32_t mini_list;
    uint32_t result;
    uint32_t second_result;
    uint32_t vtable;
    uint32_t fn;

    alloc_bytes[0] = ORIG_STACK(uint8_t, 0x10);
    alloc_bytes[1] = ORIG_STACK(uint8_t, 0x11);
    alloc_bytes[2] = ORIG_STACK(uint8_t, 0x12);
    alloc_bytes[3] = ORIG_STACK(uint8_t, 0x13);
    card_slot = card;
    spot_slot = (uint32_t)spot;

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x1c) = ADDR(CardArt_Vtable);

    previous_users = CardArt_Users;
    CardArt_Users = previous_users + 1;
    if (previous_users == 0) {
        full_list = CALL(Mem_Alloc, 0x8c);
        if (full_list != 0) {
            CALL(ImageList_Construct, (void *)full_list);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)full_list + 0x7c, (void *)&alloc_bytes[0]);
            FIELD(uint32_t, (void *)full_list, 0) = ADDR(Layout_Vtable);
        }
        CardArt_FullList = (Layout *)(full_list);

        mini_list = CALL(Mem_Alloc, 0x8c);
        if (mini_list != 0) {
            CALL(ImageList_Construct, (void *)mini_list);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)mini_list + 0x7c, (void *)&alloc_bytes[1]);
            FIELD(uint32_t, (void *)mini_list, 0) = ADDR(Layout_Vtable);
        }

        CardArt_MiniList = (Layout *)(mini_list);

        CALL(String_Construct, (uint8_t *)list_name,
              (const char *)STR(0x5eb89c, "Mege/card/list_card.txt"), (uint8_t *)&alloc_bytes[2]);
        full_list = (uint32_t)CardArt_FullList;
        vtable = FIELD(uint32_t, (void *)full_list, 0);
        fn = FIELD(uint32_t, (void *)vtable, 0);
        CALL_THIS(fn, (void *)full_list, list_name[0], list_name[1], list_name[2], list_name[3]);

        CALL(String_Construct, (uint8_t *)list_name,
              (const char *)STR(0x5eb884, "Mege/mini/list_card.txt"), (uint8_t *)&alloc_bytes[3]);
        mini_list = (uint32_t)CardArt_MiniList;
        vtable = FIELD(uint32_t, (void *)mini_list, 0);
        fn = FIELD(uint32_t, (void *)vtable, 0);
        CALL_THIS(fn, (void *)mini_list, list_name[0], list_name[1], list_name[2], list_name[3]);

        full_list = (uint32_t)CardArt_FullList;
        result = CALL(ImageList_Get, (void *)full_list, 0);
        vtable = FIELD(uint32_t, (void *)result, 0);
        fn = FIELD(uint32_t, (void *)vtable, 0x38);
        CALL_THIS(fn, (void *)result, (void *)ADDR(CardArt_FullWidth), (void *)ADDR(CardArt_FullHeight));

        mini_list = (uint32_t)CardArt_MiniList;
        second_result = CALL(ImageList_Get, (void *)mini_list, 0);
        vtable = FIELD(uint32_t, (void *)second_result, 0);
        fn = FIELD(uint32_t, (void *)vtable, 0x38);
        CALL_THIS(fn, (void *)second_result, (void *)ADDR(CardArt_MiniWidth), (void *)ADDR(CardArt_MiniHeight));
    }

    CALL(ImageList_ConstructBase, self + 0x20);
    CALL(Vector_Construct, self + 0x7c);

    FIELD(uint32_t, self, 0x20) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, self, 0x8c) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint8_t, self, 0x9c) = (uint8_t)(uint32_t)spot;
    CALL(String_Tidy, self + 0x9c, 0);
    FIELD(uint32_t, self, 0x20) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0) = ADDR(BanishEffect_Vtable);
    {
        uint16_t spot_bits = *spot;
        FIELD(uint32_t, self, 0x14) = ((spot_bits & 0x8000u) != 0) ? card : 0u;
    }
    {
        uint16_t spot_bits = *spot;
        FIELD(uint16_t, self, 0x18) = spot_bits;
    }
    FIELD(uint32_t, self, 0x10) = 0x40;

    result = CALL(String_Construct, (uint8_t *)exclusion_name,
                   (const char *)STR(0x5eba34, "duel/effect/exclusion.txt"), (void *)&spot_slot);
    second_result = CALL(String_Construct, (uint8_t *)folder_name,
                          (const char *)STR(0x5eb5e0, "Mege/y/"), (void *)&card_slot);

    CALL(String_Concat, (uint8_t *)list_name, (void *)second_result, (void *)result);

    vtable = FIELD(uint32_t, self + 0x20, 0);
    fn = FIELD(uint32_t, (void *)vtable, 0);
    CALL_THIS(fn, self + 0x20, list_name[0], list_name[1], list_name[2], list_name[3]);

    CALL(String_Tidy, (uint8_t *)folder_name, 1);
    CALL(String_Tidy, (uint8_t *)exclusion_name, 1);

    FIELD(uint32_t, self, 0x0c) = 0x120;
    CALL(Sound_Play, 0x10000024u, 0);

    return (uint32_t)self;
}
