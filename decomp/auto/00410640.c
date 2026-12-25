#include "../decomp.h"

/* destructor for a large composite object (sets vtables, tears down members in reverse order) */
GAME_FN(0x410640, THISCALL, uint32_t, sub_410640, (uint8_t *self)) {
    uint8_t *esi = self;
    uint8_t *edi, *ebx;
    uint32_t local;

    FIELD(uint32_t, esi, 0) = 0x5da574;
    edi = esi + 8;
    FIELD(uint32_t, edi, 0) = 0x5da570;
    CALL(sub_5c0310);
    CALL(sub_494000, (uint32_t)(esi ? edi : (uint8_t *)0));
    CALL(sub_443550, esi + 0xff8);
    edi = esi + 0xf68;
    CALL(RefString_Release, edi + 0x78, 1);
    ebx = edi + 0x34;
    FIELD(uint32_t, ebx, 0) = 0x5da608;
    CALL(sub_540f30, ebx);
    CALL(RefString_Release, ebx + 0x34, 1);
    CALL(sub_540e80, ebx);
    CALL(Container_Reset, edi + 0x14);
    CALL(Vector_DestroyAll, edi + 4);
    FIELD(uint32_t, esi, 0xf5c) = 0x5da57c;
    FIELD(uint32_t, esi, 0xf58) = 0x5da584;
    CALL(RegKeyList_Clear, esi + 0xf38);
    CALL_THIS(AT_sub_5be820, esi + 0xf34);
    FIELD(uint32_t, esi, 0xe0c) = 0x5da58c;
    CALL(sub_494000, esi + 0xe0c);
    edi = esi + 0x410;
    CALL(sub_547880, edi + 0x7e0);
    CALL(sub_4a6680, edi + 0x5cc);
    CALL(sub_566300, edi);
    edi = esi + 0x38c;
    FIELD(uint32_t, edi, 0) = 0x5da688;
    ebx = edi + 0x70;
    FIELD(uint32_t, ebx, 0) = STR(0x5da680, "`'A");
    CALL(SharedRef_Release_412530, ebx);
    FIELD(uint32_t, ebx, 0) = 0x5da448;
    CALL(sub_55c310, edi + 0x48);
    CALL(VectorDtorIterator_5c3c2d, edi + 4, 0x10, 4, AT_SharedRef_Dtor_412260);
    ebx = esi + 0x27c;
    FIELD(uint32_t, ebx, 0) = 0x5da594;
    edi = ebx + 0xf4;
    FIELD(uint32_t, edi, 0) = 0x5da604;
    local = (uint32_t)edi;
    CALL(sub_412a10, 0x5f3328, &local);
    CALL(Vector_DestroyAll, edi ? edi + 4 : (uint8_t *)0);
    edi = ebx + 0x68;
    CALL(RefString_Release, edi + 0x7c, 1);
    CALL(sub_40eb30, edi);
    CALL(sub_54b510, ebx);
    FIELD(uint32_t, esi, 0x248) = 0x5da5a8;
    CALL(sub_54b0f0, esi + 0x248);
    FIELD(uint32_t, esi, 0x240) = 0x5da5f4;
    CALL(sub_494000, esi + 0x240);
    CALL(sub_4a8800, esi + 0xc);
    return CALL(sub_493f70, esi);
}
