#include "../decomp.h"

/* destructor for a large composite object (sets vtables, tears down members in reverse order) */
GAME_FN(0x410640, THISCALL, uint32_t, sub_410640, (uint8_t *self)) {
    uint8_t *esi = self;
    uint8_t *edi, *ebx;
    uint32_t local;

    FIELD(uint32_t, esi, 0) = 0x5da574;
    edi = esi + 8;
    FIELD(uint32_t, edi, 0) = 0x5da570;
    CALL_CDECL(0x5c0310);
    CALL_CDECL(0x494000, (uint32_t)(esi ? edi : (uint8_t *)0));
    CALL_THIS(0x443550, esi + 0xff8);
    edi = esi + 0xf68;
    CALL_THIS(0x402850, edi + 0x78, 1);
    ebx = edi + 0x34;
    FIELD(uint32_t, ebx, 0) = 0x5da608;
    CALL_THIS(0x540f30, ebx);
    CALL_THIS(0x402850, ebx + 0x34, 1);
    CALL_THIS(0x540e80, ebx);
    CALL_THIS(0x40f9b0, edi + 0x14);
    CALL_THIS(0x43ffd0, edi + 4);
    FIELD(uint32_t, esi, 0xf5c) = 0x5da57c;
    FIELD(uint32_t, esi, 0xf58) = 0x5da584;
    CALL_THIS(0x481ef0, esi + 0xf38);
    CALL_THIS(0x5be820, esi + 0xf34);
    FIELD(uint32_t, esi, 0xe0c) = 0x5da58c;
    CALL_CDECL(0x494000, esi + 0xe0c);
    edi = esi + 0x410;
    CALL_THIS(0x547880, edi + 0x7e0);
    CALL_THIS(0x4a6680, edi + 0x5cc);
    CALL_THIS(0x566300, edi);
    edi = esi + 0x38c;
    FIELD(uint32_t, edi, 0) = 0x5da688;
    ebx = edi + 0x70;
    FIELD(uint32_t, ebx, 0) = 0x5da680;
    CALL_THIS(0x412530, ebx);
    FIELD(uint32_t, ebx, 0) = 0x5da448;
    CALL_THIS(0x55c310, edi + 0x48);
    CALL_STD(0x5c3c2d, edi + 4, 0x10, 4, 0x412260);
    ebx = esi + 0x27c;
    FIELD(uint32_t, ebx, 0) = 0x5da594;
    edi = ebx + 0xf4;
    FIELD(uint32_t, edi, 0) = 0x5da604;
    local = (uint32_t)edi;
    CALL_THIS(0x412a10, 0x5f3328, &local);
    CALL_THIS(0x43ffd0, edi ? edi + 4 : (uint8_t *)0);
    edi = ebx + 0x68;
    CALL_THIS(0x402850, edi + 0x7c, 1);
    CALL_THIS(0x40eb30, edi);
    CALL_THIS(0x54b510, ebx);
    FIELD(uint32_t, esi, 0x248) = 0x5da5a8;
    CALL_THIS(0x54b0f0, esi + 0x248);
    FIELD(uint32_t, esi, 0x240) = 0x5da5f4;
    CALL_CDECL(0x494000, esi + 0x240);
    CALL_THIS(0x4a8800, esi + 0xc);
    return CALL_THIS(0x493f70, esi);
}
