#include "../decomp.h"

/* constructor for the main game object; initializes embedded arrays and objects and the one-time global card lists */
GAME_FN(0x444eb0, THISCALL, uint32_t, Prize_Construct, (uint8_t *self)) {
    uint8_t unk = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);

    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint8_t, self, 0x18) = 1;
    FIELD(uint8_t, self, 0x3c) = 0;

    CALL(Array_ConstructEach, self + 0x40, 0xdc, 3, AT_TextSprite_Init, AT_TextSprite_Destruct);
    CALL(Array_ConstructEach, self + 0x2d4, 0x20, 8, AT_Spark_Construct, 0x445230);
    FIELD(uint32_t, self, 0x3d4) = ADDR(CardArt_Vtable);

    uint32_t old = CardArt_Users;
    CardArt_Users = old + 1;
    if (old == 0) {
        uint8_t *obj1 = (uint8_t *)CALL(Mem_Alloc, 0x8c);
        if (obj1 != NULL) {
            CALL(ImageList_Construct, obj1);
            FIELD(uint8_t, obj1, 0x7c) = unk;
            CALL(String_Tidy, obj1 + 0x7c, 0);
            FIELD(uint32_t, obj1, 0) = ADDR(Layout_Vtable);
        } else {
            obj1 = NULL;
        }

        CardArt_FullList = (Layout *)((uint32_t)obj1);

        uint8_t *obj2 = (uint8_t *)CALL(Mem_Alloc, 0x8c);
        if (obj2 != NULL) {
            CALL(ImageList_Construct, obj2);
            CALL(Vector_ConstructWithAlloc, obj2 + 0x7c, &unk);
            FIELD(uint32_t, obj2, 0) = ADDR(Layout_Vtable);
        } else {
            obj2 = NULL;
        }

        CardArt_MiniList = (Layout *)((uint32_t)obj2);

        uint32_t temp1[4] = {0, 0, 0, 0};
        ((uint8_t *)temp1)[0] = unk;
        CALL(String_Tidy, temp1, 0);
        CALL(String_AssignN, temp1, STR(0x5eb89c, "Mege/card/list_card.txt"), __builtin_strlen((char *)STR(0x5eb89c, "Mege/card/list_card.txt")));

        uint8_t *g1 = (uint8_t *)(uint32_t)CardArt_FullList;
        uint32_t *vt1 = *(uint32_t **)g1;
        CALL_THIS(vt1[0], g1, temp1[0], temp1[1], temp1[2], temp1[3]);

        uint32_t temp2[4] = {0, 0, 0, 0};
        ((uint8_t *)temp2)[0] = unk;
        CALL(String_Tidy, temp2, 0);
        CALL(String_AssignN, temp2, STR(0x5eb884, "Mege/mini/list_card.txt"), __builtin_strlen((char *)STR(0x5eb884, "Mege/mini/list_card.txt")));

        uint8_t *g2 = (uint8_t *)(uint32_t)CardArt_MiniList;
        uint32_t *vt2 = *(uint32_t **)g2;
        CALL_THIS(vt2[0], g2, temp2[0], temp2[1], temp2[2], temp2[3]);

        uint8_t *r1 = (uint8_t *)CALL(ImageList_Get, g1, 0);
        uint32_t *rvt1 = *(uint32_t **)r1;
        CALL_THIS(rvt1[14], r1, 0x5f2ffc, 0x5f3000);

        uint8_t *r2 = (uint8_t *)CALL(ImageList_Get, g2, 0);
        uint32_t *rvt2 = *(uint32_t **)r2;
        CALL_THIS(rvt2[14], r2, 0x5f3004, 0x5f3008);
    }

    CALL(Surface_Construct, self + 0x3d8);
    CALL(Surface_Construct, self + 0x458);

    uint8_t *sub = self + 0x4d8;
    CALL(AssetList_Construct, sub);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_BaseVtable);
    CALL(Vector_ConstructWithAlloc, sub + 0x5c, &unk);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = unk;
    CALL(String_Tidy, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0) = ADDR(Prize_Vtable);
    CALL(Prize_PickCards, self);
    CALL(Prize_InitCardList, self);

    return (uint32_t)self;
}
