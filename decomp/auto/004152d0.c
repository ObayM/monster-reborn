#include "../decomp.h"

/* constructor: sets up object, loads "Mege/y/" + "bust_up/start.txt" via the vtable, picks random 0..2, and sets up the global at DuelTransition_Instance */
GAME_FN(0x4152d0, THISCALL, uint32_t, BustUpStart_Construct, (uint8_t *self)) {
    uint8_t pad[2] = {0, 0};
    uint32_t strA[4];
    uint32_t strB[4];
    uint32_t tmp[4];
    uint8_t *sub = self + 0x18;
    uint32_t sA, sB, n, i, r;

    CALL(ScreenObject_Construct, self, 2);
    FIELD(uint32_t, self, 0x14) = 0;
    CALL(ImageList_ConstructBase, sub);
    CALL(Vector_Construct, sub + 0x5c);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = pad[0];
    CALL(String_Tidy, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(BustUpStart_BaseVtable);

    sA = CALL(String_Construct, strA, (uint32_t)STR(0x5eb814, "bust_up/start.txt"), (uint32_t)&pad[0]);
    sB = CALL(String_Construct, strB, (uint32_t)STR(0x5eb5e0, "Mege/y/"), (uint32_t)&pad[1]);
    CALL(String_Concat, tmp, sB, sA);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[0], sub, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL(String_Tidy, strB, 1);
    CALL(String_Tidy, strA, 1);

    i = 0;
    n = CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[9], sub);
    if ((int32_t)n > 0) {
        do {
            CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[2], sub, i, 0xffffffff);
            i++;
            n = CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[9], sub);
        } while ((int32_t)i < (int32_t)n);
    }

    r = CALL(Random_Next, 0x5f25e8);
    FIELD(uint32_t, self, 0x10) = r % 3;

    if (DuelTransition_Instance != 0 && FIELD(uint8_t, DuelTransition_Instance, 4) == 0) {
        FIELD(uint8_t, DuelTransition_Instance, 5) = 1;
        FIELD(uint32_t, DuelTransition_Instance, 8) = 3;
        FIELD(uint32_t, DuelTransition_Instance, 0x10) = 0x20;
    }
    return (uint32_t)self;
}
