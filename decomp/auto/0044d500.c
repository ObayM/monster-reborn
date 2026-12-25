#include "../decomp.h"

/* destructor of a large game object: tears down its members in reverse order and resets vtables */
GAME_FN(0x44d500, THISCALL, void, sub_44d500, (uint8_t *self)) {
    uint8_t *edi, *ebx;
    uint32_t loc;

    edi = self + 0x1338;
    FIELD(uint32_t, edi, 0) = 0x5db218;
    CALL(SharedRef_Release, edi);
    FIELD(uint32_t, edi, 0) = 0x5da448;

    edi = self + 0x1324;
    FIELD(uint32_t, edi, 0) = 0x5da604;
    loc = (uint32_t)edi;
    CALL(sub_412a10, 0x5f3328, &loc);
    CALL(Vector_DestroyAll, edi ? (uint32_t)(edi + 4) : 0);

    edi = self + 0x1304;
    FIELD(uint32_t, edi, 0) = 0x5db220;
    CALL(SharedRef_Release, edi);
    FIELD(uint32_t, edi, 0) = 0x5da448;

    edi = self + 0x12ec;
    FIELD(uint32_t, edi, 0) = 0x5da604;
    loc = (uint32_t)edi;
    CALL(sub_412a10, 0x5f3328, &loc);
    CALL(Vector_DestroyAll, edi ? (uint32_t)(edi + 4) : 0);

    edi = self + 0x12d8;
    FIELD(uint32_t, edi, 0) = 0x5da604;
    loc = (uint32_t)edi;
    CALL(sub_412a10, 0x5f3328, &loc);
    CALL(Vector_DestroyAll, edi ? (uint32_t)(edi + 4) : 0);

    edi = self + 0x1230;
    ebx = edi + 0x1c;
    CALL(RefString_Release, ebx + 0x7c, 1);
    CALL(sub_40eb30, ebx);
    CALL(sub_45cfe0, edi);

    edi = self + 0x1160;
    CALL(sub_413e90, edi + 0xc4);
    ebx = edi + 0x38;
    CALL(RefString_Release, ebx + 0x7c, 1);
    CALL(sub_40eb30, ebx);
    CALL(sub_45cfe0, edi);

    edi = self + 0x1008;
    CALL(sub_40ddb0, edi + 0xb8);
    CALL(sub_44d840, edi + 0x10);
    CALL(sub_45cfe0, edi);

    edi = self + 0xe68;
    FIELD(uint32_t, self, 0x1000) = 0x5db230;
    ebx = edi + 0x10c;
    CALL(RefString_Release, ebx + 0x7c, 1);
    CALL(sub_40eb30, ebx);
    CALL(sub_40ddb0, edi + 0x80);
    CALL(VectorDtorIterator_5c3c2d, edi, 0x40, 2, 0x44cc40);

    edi = self + 0x47c;
    CALL(sub_40dee0, edi + 0x8c0);
    CALL(VectorDtorIterator_5c3c2d, edi, 0x460, 2, 0x44c9a0);

    edi = self + 0x310;
    CALL(SharedRef_Dtor_412260, edi + 0x15c);
    CALL(sub_45cfe0, edi + 0x140);
    CALL(sub_40ddb0, edi + 0xb4);
    CALL(sub_40ddb0, edi + 0x28);
    CALL(sub_45cfe0, edi);

    edi = self + 0x3c;
    CALL(SharedRefHolder_Dtor, edi + 0x26c);
    CALL(sub_40ddb0, edi + 0x1e0);
    CALL(sub_41b080, edi);

    FIELD(uint32_t, self, 0x10) = 0x5db234;
    GAME_VAR(uint32_t, 0x5f3400) = 0;
    FIELD(uint32_t, self, 0) = 0x5db258;
}
