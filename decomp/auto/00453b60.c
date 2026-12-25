#include "../types/image_list.h"
#include "../pictures.h"

/* Constructs the Exodia effect object, creating the shared card picture lists the first time. */
GAME_FN(0x453b60, THISCALL, uint8_t *, ExodiaEffect_Construct, (uint8_t *self))
{
    uint32_t name[4] = {0};     /* a std::string passed by value */
    uint8_t *gf = (uint8_t *)guest_frame();

    *(uint32_t *)(gf + 0x18) = (uint32_t)self;
    CALL(ScreenObject_Construct, self, 2);

    *(uint32_t *)(self + 0x10) = 0xfffffffc;
    *(uint8_t *)(self + 0x14) = 1;

    Layout *layout = (Layout *)(self + 0x18);
    *(uint32_t *)(gf + 0x14) = (uint32_t)layout;
    CALL(ImageList_ConstructBase, layout);

    CALL(Vector_Construct, &layout->list.images);

    *(uint32_t *)layout = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = ORIG_STACK(uint8_t, 0x10);
    CALL(String_Tidy, &layout->name, 0);

    *(uint32_t *)layout = ADDR(Layout_Vtable);
    *(uint32_t *)(self + 0xa4) = ADDR(CardArt_Vtable);

    uint32_t users = CardArt_Users;
    CardArt_Users = users + 1;
    if (users == 0) {
        uint32_t full = CALL(Mem_Alloc, sizeof(Layout));
        *(uint32_t *)(gf + 0x14) = full;
        if (full != 0) {
            CALL(ImageList_Construct, full);
            CALL(Vector_ConstructWithAlloc, full + 0x7c, gf + 0x10);
            *(uint32_t *)full = ADDR(Layout_Vtable);
        }
        CardArt_FullList = (Layout *)full;

        uint32_t mini = CALL(Mem_Alloc, sizeof(Layout));
        *(uint32_t *)(gf + 0x14) = mini;
        if (mini != 0) mini = CALL(Layout_Construct, mini);
        CardArt_MiniList = (Layout *)mini;

        *(uint32_t *)(gf + 0x14) = (uint32_t)name;
        CALL(String_Construct, name, STR(0x5eb89c, "Mege/card/list_card.txt"), gf + 0x11);
        uint32_t *full_list = (uint32_t *)CardArt_FullList;
        uint32_t full_vtbl = *full_list;
        CALL_THIS(*(uint32_t *)full_vtbl, full_list, name[0], name[1], name[2], name[3]);

        *(uint32_t *)(gf + 0x14) = (uint32_t)name;
        CALL(String_Construct, name, STR(0x5eb884, "Mege/mini/list_card.txt"), gf + 0x12);
        uint32_t *mini_list = (uint32_t *)CardArt_MiniList;
        uint32_t mini_vtbl = *mini_list;
        CALL_THIS(*(uint32_t *)mini_vtbl, mini_list, name[0], name[1], name[2], name[3]);

        uint32_t *picture = (uint32_t *)CALL(ImageList_Get, CardArt_FullList, 0);
        uint32_t picture_vtbl = *picture;
        CALL_THIS(*(uint32_t *)(picture_vtbl + 0x38), picture, (uint32_t *)ADDR(CardArt_FullWidth), (uint32_t *)ADDR(CardArt_FullHeight));

        picture = (uint32_t *)CALL(ImageList_Get, CardArt_MiniList, 0);
        picture_vtbl = *picture;
        CALL_THIS(*(uint32_t *)(picture_vtbl + 0x38), picture, (uint32_t *)ADDR(CardArt_MiniWidth), (uint32_t *)ADDR(CardArt_MiniHeight));
    }

    uint32_t *objects = (uint32_t *)(self + 0xa8);
    *(uint32_t *)(gf + 0x1c) = (uint32_t)objects;
    CALL(Vector_ConstructWithAlloc, self + 0xac, gf + 0x13);
    *objects = ADDR(ObjectList_Vtable);

    *(uint32_t *)(gf + 0x14) = (uint32_t)objects;
    uint32_t *node = (uint32_t *)CALL(DwordMap_InsertUnique, (uint32_t *)ADDR(ObjectList_Set), (uint32_t *)(gf + 0x28), (uint32_t *)(gf + 0x14));
    *(uint32_t *)(gf + 0x20) = node[0];
    *(uint32_t *)(gf + 0x24) = node[1];
    CALL(Pair_SetValueFlag, gf + 0x30, (uint32_t *)(gf + 0x20), (uint32_t *)(gf + 0x24));

    *(uint32_t *)self = ADDR(ExodiaEffect_Vtable);

    uint32_t transition = DuelTransition_Instance;
    if (transition != 0 && *(uint8_t *)(transition + 4) == 0) {
        *(uint8_t *)(transition + 5) = 1;
        *(uint32_t *)(transition + 8) = 0;
        *(uint32_t *)(transition + 0x10) = 0x20;
    }

    uint32_t file = CALL(String_Construct, gf + 0x48, STR(0x5ebde0, "duel/exodia/exodia.txt"), gf + 0x12);
    uint32_t folder = CALL(String_Construct, gf + 0x38, STR(0x5eb5e0, "Mege/y/"), gf + 0x11);

    *(uint32_t *)(gf + 0x1c) = (uint32_t)name;
    CALL(String_Concat, name, folder, file);

    uint32_t vtbl = *(uint32_t *)layout;
    CALL_THIS(*(uint32_t *)vtbl, layout, name[0], name[1], name[2], name[3]);

    CALL(String_Tidy, gf + 0x38, 1);
    CALL(String_Tidy, gf + 0x48, 1);

    return self;
}
