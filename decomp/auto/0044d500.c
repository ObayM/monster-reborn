#include "../decomp.h"

/* destructor of a large game object: tears down its members in reverse order and resets vtables */
GAME_FN(0x44d500, THISCALL, void, sub_44d500, (uint8_t *self)) {
    uint8_t *edi, *ebx;
    uint32_t loc;

    edi = self + 0x1338;
    FIELD(uint32_t, edi, 0) = 0x5db218;
    CALL_THIS(0x443050, edi);
    FIELD(uint32_t, edi, 0) = 0x5da448;

    edi = self + 0x1324;
    FIELD(uint32_t, edi, 0) = 0x5da604;
    loc = (uint32_t)edi;
    CALL_THIS(0x412a10, 0x5f3328, &loc);
    CALL_THIS(0x43ffd0, edi ? (uint32_t)(edi + 4) : 0);

    edi = self + 0x1304;
    FIELD(uint32_t, edi, 0) = 0x5db220;
    CALL_THIS(0x443050, edi);
    FIELD(uint32_t, edi, 0) = 0x5da448;

    edi = self + 0x12ec;
    FIELD(uint32_t, edi, 0) = 0x5da604;
    loc = (uint32_t)edi;
    CALL_THIS(0x412a10, 0x5f3328, &loc);
    CALL_THIS(0x43ffd0, edi ? (uint32_t)(edi + 4) : 0);

    edi = self + 0x12d8;
    FIELD(uint32_t, edi, 0) = 0x5da604;
    loc = (uint32_t)edi;
    CALL_THIS(0x412a10, 0x5f3328, &loc);
    CALL_THIS(0x43ffd0, edi ? (uint32_t)(edi + 4) : 0);

    edi = self + 0x1230;
    ebx = edi + 0x1c;
    CALL_THIS(0x402850, ebx + 0x7c, 1);
    CALL_THIS(0x40eb30, ebx);
    CALL_THIS(0x45cfe0, edi);

    edi = self + 0x1160;
    CALL_THIS(0x413e90, edi + 0xc4);
    ebx = edi + 0x38;
    CALL_THIS(0x402850, ebx + 0x7c, 1);
    CALL_THIS(0x40eb30, ebx);
    CALL_THIS(0x45cfe0, edi);

    edi = self + 0x1008;
    CALL_THIS(0x40ddb0, edi + 0xb8);
    CALL_THIS(0x44d840, edi + 0x10);
    CALL_THIS(0x45cfe0, edi);

    edi = self + 0xe68;
    FIELD(uint32_t, self, 0x1000) = 0x5db230;
    ebx = edi + 0x10c;
    CALL_THIS(0x402850, ebx + 0x7c, 1);
    CALL_THIS(0x40eb30, ebx);
    CALL_THIS(0x40ddb0, edi + 0x80);
    CALL_STD(0x5c3c2d, edi, 0x40, 2, 0x44cc40);

    edi = self + 0x47c;
    CALL_THIS(0x40dee0, edi + 0x8c0);
    CALL_STD(0x5c3c2d, edi, 0x460, 2, 0x44c9a0);

    edi = self + 0x310;
    CALL_THIS(0x412260, edi + 0x15c);
    CALL_THIS(0x45cfe0, edi + 0x140);
    CALL_THIS(0x40ddb0, edi + 0xb4);
    CALL_THIS(0x40ddb0, edi + 0x28);
    CALL_THIS(0x45cfe0, edi);

    edi = self + 0x3c;
    CALL_THIS(0x41c2a0, edi + 0x26c);
    CALL_THIS(0x40ddb0, edi + 0x1e0);
    CALL_THIS(0x41b080, edi);

    FIELD(uint32_t, self, 0x10) = 0x5db234;
    GAME_VAR(uint32_t, 0x5f3400) = 0;
    FIELD(uint32_t, self, 0) = 0x5db258;
}
