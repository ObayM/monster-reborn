#include "../decomp.h"

/* constructs the duel subsystem, initialising every embedded sub-object and registering it in globals */
GAME_FN(0x44c3e0, THISCALL, uint8_t *, DuelField_Construct, (uint8_t *self)) {
    uint8_t *p10;
    uint8_t *edi;
    uint8_t *ebp;
    uint32_t local_14[2];
    uint32_t local_20;
    uint32_t eax_val, edx_val;

    FIELD(uint8_t, self, 0x8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x0) = ADDR(Screen_Vtable);

    p10 = self + 0x10;
    FIELD(uint8_t, p10, 0x4) = 0;
    FIELD(uint8_t, p10, 0x5) = 0;
    FIELD(uint32_t, p10, 0xc) = 0;
    FIELD(uint32_t, p10, 0x10) = 0x20;
    FIELD(uint32_t, p10, 0x24) = 0;
    FIELD(uint32_t, p10, 0x0) = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = (uint32_t)p10;
    FIELD(uint32_t, p10, 0x18) = 0;
    FIELD(uint32_t, p10, 0x14) = 0;
    FIELD(uint32_t, p10, 0x20) = 0;
    FIELD(uint32_t, p10, 0x1c) = 0;

    CALL(DuelDetail_Construct, self + 0x3c);
    CALL(FieldView_Construct, self + 0x310);

    edi = self + 0x47c;
    CALL(Array_ConstructEach, edi, 0x460, 2, AT_SideViews_Construct, AT_SideViews_Destruct);
    CALL(AffectMarks_Construct, edi + 0x8c0);
    Duel_CardViews = (uint32_t)edi;
    CALL(Pile_SetPlace, edi + 0x160, 0, 0xd, 0);
    CALL(Pile_SetPlace, edi + 0x220, 0, 0xc, 0);
    CALL(Pile_SetPlace, edi + 0x2e0, 0, 0xe, 0);
    CALL(Pile_SetPlace, edi + 0x3a0, 0, 0xf, 0);
    CALL(Pile_SetPlace, edi + 0x5c0, 1, 0xd, 0);
    CALL(Pile_SetPlace, edi + 0x680, 1, 0xc, 0);
    CALL(Pile_SetPlace, edi + 0x740, 1, 0xe, 0);
    CALL(Pile_SetPlace, edi + 0x800, 1, 0xf, 0);

    edi = self + 0xe68;
    CALL(Array_ConstructEach, edi, 0x40, 2, AT_LifeDisplay_Construct, AT_LifeDisplay_Destruct);
    ebp = edi + 0x80;
    CALL(Layout_Construct, ebp);
    CALL(Layout_Construct, edi + 0x10c);
    CALL(ImageList_LoadGameFile, ebp, STR(0x5ebcb4, "duel/life/lifepoint.txt"));
    CALL(ImageList_LoadGameFile, edi + 0x10c, STR(0x5ebca0, "duel/life/match.txt"));
    FIELD(uint32_t, edi, 0x20) = 0;
    FIELD(uint32_t, edi, 0x10) = (uint32_t)edi;
    FIELD(uint32_t, edi, 0x60) = 1;
    FIELD(uint32_t, edi, 0x50) = (uint32_t)edi;

    FIELD(uint32_t, self, 0x1000) = ADDR(DuelPointer_Vtable);
    Duel_Pointer = (uint32_t)(self + 0x1000);
    CALL(PhaseButtons_Construct, self + 0x1008, 0);
    CALL(AttackDisplay_Construct, self + 0x1160);
    CALL(HelpTip_Construct, self + 0x1230);
    CALL(ObjectList_Construct, self + 0x12d8);
    FIELD(uint32_t, self, 0x12d8) = ADDR(PlaceMarks_Vtable);
    PlaceMarks_Instance = (PlaceMarks *)((uint32_t)(self + 0x12d8));
    CALL(ObjectList_Construct, self + 0x12ec);
    FIELD(uint32_t, self, 0x12ec) = ADDR(ChainMarks_Vtable);
    ChainMarks_Instance = (ChainMarks *)((uint32_t)(self + 0x12ec));

    CALL(Duel_Init, self + 0x1300,
              Duel_SetupSeat,
              Duel_SetupOrder,
              Duel_Seed);
    FIELD(uint32_t, self, 0x1308) = 0;
    FIELD(uint32_t, self, 0x1304) = ADDR(PopupRef_Vtable);
    FIELD(uint32_t, self, 0x1310) = 0;
    FIELD(uint32_t, self, 0x130c) = 0;

    edi = self + 0x1324;
    local_14[0] = ORIG_STACK(uint32_t, 0x1c);
    local_14[1] = ORIG_STACK(uint32_t, 0x20);
    CALL(Vector_Construct, edi + 4);
    FIELD(uint32_t, edi, 0x0) = ADDR(ObjectList_Vtable);
    local_20 = (uint32_t)edi;
    CALL(Map_InsertObjectList, (uint8_t *)0x5f3328, (uint32_t)local_14, (uint32_t)&local_20);

    FIELD(uint32_t, self, 0x133c) = 0;
    FIELD(uint32_t, self, 0x1338) = ADDR(TutorialRef_Vtable);
    FIELD(uint32_t, self, 0x1344) = 0;
    FIELD(uint32_t, self, 0x1340) = 0;

    FIELD(uint32_t, self, 0x0) = ADDR(DuelField_Vtable);
    eax_val = Phase_Buttons;
    edx_val = Duel_SetupOrder;
    FIELD(uint32_t, (uint8_t *)eax_val, 0x144) = edx_val;

    return self;
}
