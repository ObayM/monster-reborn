#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/surface.h"

/* Constructs the Exodia effect object, creating the shared card picture lists the first time. */
GAME_FN(0x453b60, THISCALL, uint8_t *, ExodiaEffect_Construct, (uint8_t *self))
{
    uint32_t name[4] = {0};     /* a std::string passed by value */
    uint8_t *gf = (uint8_t *)guest_frame();
    void **this_slot = (void **)(gf + 0x14);    /* where the original noted the this pointer of each call */
    void **result_slot = (void **)(gf + 0x1c);
    uint32_t *pair_slot = (uint32_t *)(gf + 0x20);

    *(void **)(gf + 0x18) = self;
    CALL(ScreenObject_Construct, self, 2);

    *(uint32_t *)(self + 0x10) = 0xfffffffc;
    *(uint8_t *)(self + 0x14) = 1;

    Layout *pictures = &FIELD(Layout, self, 0x18);
    *this_slot = pictures;
    CALL(ImageList_ConstructBase, pictures);

    CALL(Vector_Construct, &pictures->list.images);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = ORIG_STACK(uint8_t, 0x10);
    CALL(String_Tidy, &pictures->name, 0);

    pictures->list.vtbl = ADDR(Layout_Vtable);
    *(uint32_t *)(self + 0xa4) = ADDR(CardArt_Vtable);

    if (CardArt_Users++ == 0) {
        Layout *full = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        *this_slot = full;
        if (full != 0) {
            CALL(ImageList_Construct, full);
            CALL(Vector_ConstructWithAlloc, &full->name, gf + 0x10);
            full->list.vtbl = ADDR(Layout_Vtable);
        }
        CardArt_FullList = full;

        Layout *mini = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        *this_slot = mini;
        if (mini != 0) mini = (Layout *)CALL(Layout_Construct, mini);
        CardArt_MiniList = mini;

        *this_slot = name;
        CALL(String_Construct, name, STR(0x5eb89c, "Mege/card/list_card.txt"), gf + 0x11);
        CALL_THIS(VIRTUAL(CardArt_FullList, 0), CardArt_FullList, name[0], name[1], name[2], name[3]);

        *this_slot = name;
        CALL(String_Construct, name, STR(0x5eb884, "Mege/mini/list_card.txt"), gf + 0x12);
        CALL_THIS(VIRTUAL(CardArt_MiniList, 0), CardArt_MiniList, name[0], name[1], name[2], name[3]);

        uint32_t picture = CALL(ImageList_Get, CardArt_FullList, 0);
        CALL_THIS(VIRTUAL(picture, SURFACE_GET_SIZE), picture, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        picture = CALL(ImageList_Get, CardArt_MiniList, 0);
        CALL_THIS(VIRTUAL(picture, SURFACE_GET_SIZE), picture, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    uint32_t *object_list = (uint32_t *)(self + 0xa8);
    *result_slot = object_list;
    CALL(Vector_ConstructWithAlloc, object_list + 1, gf + 0x13);
    *object_list = ADDR(ObjectList_Vtable);

    *this_slot = object_list;
    uint32_t *node = (uint32_t *)CALL(DwordMap_InsertUnique, ADDR(ObjectList_Set), gf + 0x28, this_slot);
    pair_slot[0] = node[0];
    pair_slot[1] = node[1];
    CALL(Pair_SetValueFlag, gf + 0x30, pair_slot, pair_slot + 1);

    *(uint32_t *)self = ADDR(ExodiaEffect_Vtable);

    uint8_t *transition = (uint8_t *)DuelTransition_Instance;
    if (transition != 0 && transition[4] == 0) {
        transition[5] = 1;
        *(uint32_t *)(transition + 8) = 0;
        *(uint32_t *)(transition + 0x10) = 0x20;
    }

    uint32_t file = CALL(String_Construct, gf + 0x48, STR(0x5ebde0, "duel/exodia/exodia.txt"), gf + 0x12);
    uint32_t folder = CALL(String_Construct, gf + 0x38, STR(0x5eb5e0, "Mege/y/"), gf + 0x11);

    *result_slot = name;
    CALL(String_Concat, name, folder, file);

    CALL_THIS(VIRTUAL(pictures, 0), pictures, name[0], name[1], name[2], name[3]);

    CALL(String_Tidy, gf + 0x38, 1);
    CALL(String_Tidy, gf + 0x48, 1);

    return self;
}
