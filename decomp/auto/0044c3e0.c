#include "../decomp.h"

/* constructs the duel subsystem, initialising every embedded sub-object and registering it in globals */
GAME_FN(0x44c3e0, THISCALL, uint8_t *, DuelSubsystem_Ctor, (uint8_t *self)) {
    uint8_t *p10;
    uint8_t *edi;
    uint8_t *ebp;
    uint32_t local_14[2];
    uint32_t local_20;
    uint32_t eax_val, edx_val;

    FIELD(uint8_t, self, 0x8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x0) = 0x5db238;

    p10 = self + 0x10;
    FIELD(uint8_t, p10, 0x4) = 0;
    FIELD(uint8_t, p10, 0x5) = 0;
    FIELD(uint32_t, p10, 0xc) = 0;
    FIELD(uint32_t, p10, 0x10) = 0x20;
    FIELD(uint32_t, p10, 0x24) = 0;
    FIELD(uint32_t, p10, 0x0) = 0x5db234;
    GAME_VAR(uint32_t, 0x5f3400) = (uint32_t)p10;
    FIELD(uint32_t, p10, 0x18) = 0;
    FIELD(uint32_t, p10, 0x14) = 0;
    FIELD(uint32_t, p10, 0x20) = 0;
    FIELD(uint32_t, p10, 0x1c) = 0;

    CALL(DuelDetail_Ctor, self + 0x3c);
    CALL(sub_449330, self + 0x310);

    edi = self + 0x47c;
    CALL(Array_ForEachStride, edi, 0x460, 2, AT_DeckHolder_Ctor, 0x44c9a0);
    CALL(sub_40dac0, edi + 0x8c0);
    GAME_VAR(uint32_t, 0x5f300c) = (uint32_t)edi;
    CALL(sub_43c550, edi + 0x160, 0, 0xd, 0);
    CALL(sub_43c550, edi + 0x220, 0, 0xc, 0);
    CALL(sub_43c550, edi + 0x2e0, 0, 0xe, 0);
    CALL(sub_43c550, edi + 0x3a0, 0, 0xf, 0);
    CALL(sub_43c550, edi + 0x5c0, 1, 0xd, 0);
    CALL(sub_43c550, edi + 0x680, 1, 0xc, 0);
    CALL(sub_43c550, edi + 0x740, 1, 0xe, 0);
    CALL(sub_43c550, edi + 0x800, 1, 0xf, 0);

    edi = self + 0xe68;
    CALL(Array_ForEachStride, edi, 0x40, 2, 0x47c310, 0x44cc40);
    ebp = edi + 0x80;
    CALL(sub_41ae80, ebp);
    CALL(sub_41ae80, edi + 0x10c);
    CALL(sub_413db0, ebp, STR(0x5ebcb4, "duel/life/lifepoint.txt"));
    CALL(sub_413db0, edi + 0x10c, STR(0x5ebca0, "duel/life/match.txt"));
    FIELD(uint32_t, edi, 0x20) = 0;
    FIELD(uint32_t, edi, 0x10) = (uint32_t)edi;
    FIELD(uint32_t, edi, 0x60) = 1;
    FIELD(uint32_t, edi, 0x50) = (uint32_t)edi;

    FIELD(uint32_t, self, 0x1000) = 0x5db230;
    GAME_VAR(uint32_t, Duel_Pointer) = (uint32_t)(self + 0x1000);
    CALL(DuelPhase_Ctor, self + 0x1008, 0);
    CALL(DuelObj_Construct, self + 0x1160);
    CALL(sub_45e250, self + 0x1230);
    CALL(sub_40fbb0, self + 0x12d8);
    FIELD(uint32_t, self, 0x12d8) = 0x5db22c;
    GAME_VAR(uint32_t, 0x5f3404) = (uint32_t)(self + 0x12d8);
    CALL(sub_40fbb0, self + 0x12ec);
    FIELD(uint32_t, self, 0x12ec) = 0x5db228;
    GAME_VAR(uint32_t, 0x5f3018) = (uint32_t)(self + 0x12ec);

    CALL(Duel_Init, self + 0x1300,
              GAME_VAR(uint32_t, 0x5f3288),
              GAME_VAR(uint32_t, 0x5f328c),
              GAME_VAR(uint32_t, 0x5f3290));
    FIELD(uint32_t, self, 0x1308) = 0;
    FIELD(uint32_t, self, 0x1304) = 0x5db220;
    FIELD(uint32_t, self, 0x1310) = 0;
    FIELD(uint32_t, self, 0x130c) = 0;

    edi = self + 0x1324;
    local_14[0] = ORIG_STACK(uint32_t, 0x1c);
    local_14[1] = ORIG_STACK(uint32_t, 0x20);
    CALL(sub_44c710, edi + 4);
    FIELD(uint32_t, edi, 0x0) = 0x5da604;
    local_20 = (uint32_t)edi;
    CALL(sub_44e060, (uint8_t *)0x5f3328, (uint32_t)local_14, (uint32_t)&local_20);

    FIELD(uint32_t, self, 0x133c) = 0;
    FIELD(uint32_t, self, 0x1338) = 0x5db218;
    FIELD(uint32_t, self, 0x1344) = 0;
    FIELD(uint32_t, self, 0x1340) = 0;

    FIELD(uint32_t, self, 0x0) = 0x5db1f8;
    eax_val = GAME_VAR(uint32_t, Phase_Buttons);
    edx_val = GAME_VAR(uint32_t, 0x5f328c);
    FIELD(uint32_t, (uint8_t *)eax_val, 0x144) = edx_val;

    return self;
}
