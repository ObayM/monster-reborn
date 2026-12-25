#include "../decomp.h"

/* constructs an object, initializing its bases, local strings, and global config */
GAME_FN(0x416a00, THISCALL, uint32_t, BustUpReaction_ConstructTwoSounds,
        (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    uint32_t slot_arg4;
    uint32_t slot_arg2 = arg2;
    uint32_t str1[4];
    uint32_t str2[4];
    uint32_t str3[4];
    uint32_t initArg = ((uint8_t)arg4 != 0) ? 2u : 1u;
    uint32_t u1;
    uint32_t u3;
    uint8_t *edi;

    CALL(ScreenObject_Construct, self, initArg);

    FIELD(uint32_t, self, 0x14) = arg2;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x18) = arg3;
    FIELD(uint8_t, self, 0x1c) = (uint8_t)arg4;

    edi = self + 0x20;
    slot_arg4 = (uint32_t)edi;

    CALL(ImageList_ConstructBase, edi);
    CALL(Vector_Construct, edi + 0x5c);

    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;

    FIELD(uint8_t, edi, 0x7c) = (uint8_t)slot_arg4;
    CALL(String_Tidy, edi + 0x7c, 0u);

    FIELD(uint32_t, edi, 0x00) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xac) = ADDR(BustUpPictureRef_Vtable);
    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint32_t, self, 0xb4) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(BustUpReaction_Vtable);

    u1 = CALL(String_Construct, str1, arg1, (uint32_t)&slot_arg4);
    u3 = CALL(String_Construct, str2, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&slot_arg2);

    CALL(String_Concat, (uint32_t)str3, u3, u1);

    {
        uint32_t vtbl = FIELD(uint32_t, edi, 0x00);
        uint32_t vfn = FIELD(uint32_t, (uint8_t *)vtbl, 0x00);
        CALL_THIS(vfn, edi, str3[0], str3[1], str3[2], str3[3]);
    }

    CALL(String_Tidy, str2, 1u);
    CALL(String_Tidy, str1, 1u);

    {
        uint8_t flag = FIELD(uint8_t, self, 0x1c);
        FIELD(uint32_t, self, 0x0c) = 0xf01u;
        if (flag != 0) {
            uint8_t *p = (uint8_t *)DuelTransition_Instance;
            if (p != 0 && FIELD(uint8_t, p, 4) == 0) {
                FIELD(uint8_t, p, 5) = 1;
                p = (uint8_t *)DuelTransition_Instance;
                FIELD(uint32_t, p, 0x08) = 3;
                p = (uint8_t *)DuelTransition_Instance;
                FIELD(uint32_t, p, 0x10) = 0x20;
            }
        }
    }

    return (uint32_t)self;
}
