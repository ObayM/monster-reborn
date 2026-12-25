#include "../decomp.h"

/* constructor: initializes base subobjects, vtables and resource strings */
GAME_FN(0x48d320, THISCALL, uint32_t, Tutorial_Construct, (uint8_t *self)) {
    uint32_t str1buf[4];
    uint32_t str2buf[4];
    uint32_t tmp[4];
    uint8_t *str1 = (uint8_t *)str1buf;
    uint8_t *str2 = (uint8_t *)str2buf;
    uint8_t orig12 = ORIG_STACK(uint8_t, 0x12);
    uint8_t orig13 = ORIG_STACK(uint8_t, 0x13);
    uint8_t *edi;
    uint32_t r1, r2;

    CALL(ScreenObject_Construct, self, 0xb);

    edi = self + 0x20;
    CALL(ImageList_ConstructBase, edi);
    CALL(Vector_Construct, edi + 0x5c);

    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;
    FIELD(uint8_t, edi, 0x7c) = orig12;
    CALL(String_Tidy, edi + 0x7c, 0);
    FIELD(uint32_t, edi, 0x00) = ADDR(Layout_Vtable);

    CALL(TutorialBustUp_Construct, self + 0xac, 0);
    CALL(Balloon_Construct, self + 0x160);
    CALL(Spotlight_Construct, self + 0x224);

    FIELD(uint32_t, self, 0x00) = ADDR(Tutorial_Vtable);
    FIELD(uint32_t, self, 0x14) = 0;

    {
        uint32_t st = CALL(Replay_GetEvent);
        if (*(uint16_t *)st == 0x100) {
            uint32_t st2 = CALL(Replay_GetEvent);
            uint32_t v = *(uint16_t *)(st2 + 2);
            CALL(Tutorial_SetLock, self, v);
        }
    }

    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;

    r1 = CALL(String_Construct, str1, STR(0x5ec84c, "tutorial/back.txt"), (uint32_t)&orig12);
    r2 = CALL(String_Construct, str2, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&orig13);

    CALL(String_Concat, (uint32_t)tmp, r2, r1);

    {
        uint32_t vt = FIELD(uint32_t, edi, 0x00);
        uint32_t fn = *(uint32_t *)vt;
        CALL_THIS(fn, edi, tmp[0], tmp[1], tmp[2], tmp[3]);
    }

    CALL(String_Tidy, str2, 1);
    CALL(String_Tidy, str1, 1);

    FIELD(uint32_t, self, 0x0c) = 0xffffff00;
    FIELD(uint32_t, self, 0x168) = 4;
    FIELD(uint32_t, self, 0xb4) = 4;

    return (uint32_t)self;
}
