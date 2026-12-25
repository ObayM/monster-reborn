#include "../decomp.h"

/* constructor for the main game object; initializes embedded arrays and objects and the one-time global card lists */
GAME_FN(0x444eb0, THISCALL, uint32_t, Object_Ctor_444eb0, (uint8_t *self)) {
    uint8_t unk = ORIG_STACK(uint8_t, 0x13);

    CALL(sub_45cf80, self, 1);

    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint8_t, self, 0x18) = 1;
    FIELD(uint8_t, self, 0x3c) = 0;

    CALL(Array_ForEachStride, self + 0x40, 0xdc, 3, AT_TextSprite_Init, 0x41aad0);
    CALL(Array_ForEachStride, self + 0x2d4, 0x20, 8, 0x445140, 0x445230);
    FIELD(uint32_t, self, 0x3d4) = 0x5da888;

    uint32_t old = GAME_VAR(uint32_t, 0x5f2ff0);
    GAME_VAR(uint32_t, 0x5f2ff0) = old + 1;
    if (old == 0) {
        uint8_t *obj1 = (uint8_t *)CALL(new_54a1d0, 0x8c);
        if (obj1 != NULL) {
            CALL(Ctor_413890, obj1);
            FIELD(uint8_t, obj1, 0x7c) = unk;
            CALL(RefString_Release, obj1 + 0x7c, 0);
            FIELD(uint32_t, obj1, 0) = 0x5da45c;
        } else {
            obj1 = NULL;
        }

        GAME_VAR(uint32_t, 0x5f2ff8) = (uint32_t)obj1;

        uint8_t *obj2 = (uint8_t *)CALL(new_54a1d0, 0x8c);
        if (obj2 != NULL) {
            CALL(Ctor_413890, obj2);
            CALL(sub_486050, obj2 + 0x7c, &unk);
            FIELD(uint32_t, obj2, 0) = 0x5da45c;
        } else {
            obj2 = NULL;
        }

        GAME_VAR(uint32_t, 0x5f2ff4) = (uint32_t)obj2;

        uint32_t temp1[4] = {0, 0, 0, 0};
        ((uint8_t *)temp1)[0] = unk;
        CALL(RefString_Release, temp1, 0);
        CALL(String_AssignN, temp1, STR(0x5eb89c, "Mege/card/list_card.txt"), __builtin_strlen((char *)STR(0x5eb89c, "Mege/card/list_card.txt")));

        uint8_t *g1 = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff8);
        uint32_t *vt1 = *(uint32_t **)g1;
        CALL_THIS(vt1[0], g1, temp1[0], temp1[1], temp1[2], temp1[3]);

        uint32_t temp2[4] = {0, 0, 0, 0};
        ((uint8_t *)temp2)[0] = unk;
        CALL(RefString_Release, temp2, 0);
        CALL(String_AssignN, temp2, STR(0x5eb884, "Mege/mini/list_card.txt"), __builtin_strlen((char *)STR(0x5eb884, "Mege/mini/list_card.txt")));

        uint8_t *g2 = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff4);
        uint32_t *vt2 = *(uint32_t **)g2;
        CALL_THIS(vt2[0], g2, temp2[0], temp2[1], temp2[2], temp2[3]);

        uint8_t *r1 = (uint8_t *)CALL(sub_417f40, g1, 0);
        uint32_t *rvt1 = *(uint32_t **)r1;
        CALL_THIS(rvt1[14], r1, 0x5f2ffc, 0x5f3000);

        uint8_t *r2 = (uint8_t *)CALL(sub_417f40, g2, 0);
        uint32_t *rvt2 = *(uint32_t **)r2;
        CALL_THIS(rvt2[14], r2, 0x5f3004, 0x5f3008);
    }

    CALL(sub_4a9cc0, self + 0x3d8);
    CALL(sub_4a9cc0, self + 0x458);

    uint8_t *sub = self + 0x4d8;
    CALL(sub_549520, sub);
    FIELD(uint32_t, sub, 0) = 0x5da504;
    CALL(sub_486050, sub + 0x5c, &unk);
    FIELD(uint32_t, sub, 0) = 0x5da4b0;
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = unk;
    CALL(RefString_Release, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = 0x5da45c;

    FIELD(uint32_t, self, 0) = STR(0x5daf8c, "@RD");
    CALL(PickState_Update, self);
    CALL(InitCardList_4453d0, self);

    return (uint32_t)self;
}
