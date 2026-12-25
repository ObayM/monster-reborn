#include "../pictures.h"

/* initializes a card-list object and lazily creates the shared card-list loaders */
GAME_FN(0x456490, THISCALL, uint32_t, LinkEffect_Construct,
        (uint8_t *self, uint32_t card, uint16_t *other_spot, uint16_t *spot))
{
    uint32_t name_words[4];
    uint8_t *list;

    CALL(ScreenObject_Construct, self, 1);
    *(uint32_t *)(self + 0x10) = 0;
    *(uint32_t *)(self + 0x1c) = ADDR(CardArt_Vtable);

    {
        uint32_t previous_users = CardArt_Users;
        CardArt_Users = previous_users + 1;

        if (previous_users == 0) {
            uint8_t *layout;

            layout = (uint8_t *)CALL(Mem_Alloc, 0x8c);
            if (layout == 0) {
                GAME_VAR(uint8_t *, ADDR(CardArt_FullList)) = 0;
            } else {
                CALL(ImageList_Construct, layout);
                layout[0x7c] = (uint8_t)(uint32_t)spot;
                CALL(String_Tidy, layout + 0x7c, 0);
                *(uint32_t *)layout = ADDR(Layout_Vtable);
                GAME_VAR(uint8_t *, ADDR(CardArt_FullList)) = layout;
            }

            layout = (uint8_t *)CALL(Mem_Alloc, 0x8c);
            if (layout == 0) {
                layout = 0;
            } else {
                uint8_t alloc_dummy = ORIG_STACK(uint8_t, 0x13);
                CALL(ImageList_Construct, layout);
                CALL(Vector_ConstructWithAlloc, layout + 0x7c, &alloc_dummy);
                *(uint32_t *)layout = ADDR(Layout_Vtable);
            }
            GAME_VAR(uint8_t *, ADDR(CardArt_MiniList)) = layout;

            ((uint8_t *)name_words)[0] = (uint8_t)(uint32_t)spot;
            CALL(String_Tidy, name_words, 0);
            CALL(String_AssignN, name_words, STR(0x5eb89c, "Mege/card/list_card.txt"),
                 __builtin_strlen((char *)STR(0x5eb89c, "Mege/card/list_card.txt")));
            list = GAME_VAR(uint8_t *, ADDR(CardArt_FullList));
            {
                uint32_t vtbl = *(uint32_t *)list;
                uint32_t fn = *(uint32_t *)vtbl;
                CALL_THIS(fn, list, name_words[0], name_words[1], name_words[2], name_words[3]);
            }

            ((uint8_t *)name_words)[0] = (uint8_t)(uint32_t)spot;
            CALL(String_Tidy, name_words, 0);
            CALL(String_AssignN, name_words, STR(0x5eb884, "Mege/mini/list_card.txt"),
                 __builtin_strlen((char *)STR(0x5eb884, "Mege/mini/list_card.txt")));
            list = GAME_VAR(uint8_t *, ADDR(CardArt_MiniList));
            {
                uint32_t vtbl = *(uint32_t *)list;
                uint32_t fn = *(uint32_t *)vtbl;
                CALL_THIS(fn, list, name_words[0], name_words[1], name_words[2], name_words[3]);
            }

            list = GAME_VAR(uint8_t *, ADDR(CardArt_FullList));
            {
                uint8_t *picture = (uint8_t *)CALL(ImageList_Get, list, 0);
                uint32_t vtbl = *(uint32_t *)picture;
                uint32_t fn = *(uint32_t *)(vtbl + 0x38);
                CALL_THIS(fn, picture, (uint32_t *)ADDR(CardArt_FullWidth),
                          (uint32_t *)ADDR(CardArt_FullHeight));
            }

            list = GAME_VAR(uint8_t *, ADDR(CardArt_MiniList));
            {
                uint8_t *picture = (uint8_t *)CALL(ImageList_Get, list, 0);
                uint32_t vtbl = *(uint32_t *)picture;
                uint32_t fn = *(uint32_t *)(vtbl + 0x38);
                CALL_THIS(fn, picture, (uint32_t *)ADDR(CardArt_MiniWidth),
                          (uint32_t *)ADDR(CardArt_MiniHeight));
            }
        }
    }

    *(uint32_t *)self = ADDR(LinkEffect_Vtable);

    {
        uint32_t spot_word = *(uint16_t *)spot;
        uint32_t mask = (spot_word & 0x8000) ? 0xffffffffu : 0;
        *(uint32_t *)(self + 0x14) = card & mask;
    }
    *(uint16_t *)(self + 0x1a) = *(uint16_t *)other_spot;
    *(uint16_t *)(self + 0x18) = *(uint16_t *)spot;
    *(uint32_t *)(self + 0x0c) = 0x110;

    return (uint32_t)self;
}
