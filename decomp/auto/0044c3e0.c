#include "../types/chain_mark.h"
#include "../types/duel_field.h"
#include "../types/place_marks.h"

/* Constructs the duel screen, initialising every embedded sub-object and registering it in globals */
GAME_FN(0x44c3e0, THISCALL, uint8_t *, DuelField_Construct, (DuelField *self)) {
    self->unknown_08[0] = 0;
    self->game = 0;
    self->vtbl = ADDR(Screen_Vtable);

    uint8_t *transition = self->transition;
    FIELD(uint8_t, transition, 0x4) = 0;
    FIELD(uint8_t, transition, 0x5) = 0;
    FIELD(uint32_t, transition, 0xc) = 0;
    FIELD(uint32_t, transition, 0x10) = 0x20;
    FIELD(uint32_t, transition, 0x24) = 0;
    FIELD(uint32_t, transition, 0x0) = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = (uint32_t)transition;
    FIELD(uint32_t, transition, 0x18) = 0;
    FIELD(uint32_t, transition, 0x14) = 0;
    FIELD(uint32_t, transition, 0x20) = 0;
    FIELD(uint32_t, transition, 0x1c) = 0;

    CALL(DuelDetail_Construct, self->card_panel);
    CALL(FieldView_Construct, &self->field);

    uint8_t *cards = (uint8_t *)&self->cards;
    CALL(Array_ConstructEach, cards, 0x460, 2, AT_SideViews_Construct, AT_SideViews_Destruct);
    CALL(AffectMarks_Construct, cards + 0x8c0);
    Duel_CardViews = (uint32_t)cards;
    CALL(Pile_SetPlace, cards + 0x160, 0, 0xd, 0);
    CALL(Pile_SetPlace, cards + 0x220, 0, 0xc, 0);
    CALL(Pile_SetPlace, cards + 0x2e0, 0, 0xe, 0);
    CALL(Pile_SetPlace, cards + 0x3a0, 0, 0xf, 0);
    CALL(Pile_SetPlace, cards + 0x5c0, 1, 0xd, 0);
    CALL(Pile_SetPlace, cards + 0x680, 1, 0xc, 0);
    CALL(Pile_SetPlace, cards + 0x740, 1, 0xe, 0);
    CALL(Pile_SetPlace, cards + 0x800, 1, 0xf, 0);

    uint8_t *life = (uint8_t *)self->life;
    CALL(Array_ConstructEach, life, 0x40, 2, AT_LifeDisplay_Construct, AT_LifeDisplay_Destruct);
    uint8_t *life_pictures = life + 0x80;
    CALL(Layout_Construct, life_pictures);
    CALL(Layout_Construct, life + 0x10c);
    CALL(ImageList_LoadGameFile, life_pictures, STR(0x5ebcb4, "duel/life/lifepoint.txt"));
    CALL(ImageList_LoadGameFile, life + 0x10c, STR(0x5ebca0, "duel/life/match.txt"));
    FIELD(uint32_t, life, 0x20) = 0;
    FIELD(uint32_t, life, 0x10) = (uint32_t)life;
    FIELD(uint32_t, life, 0x60) = 1;
    FIELD(uint32_t, life, 0x50) = (uint32_t)life;

    self->pointer[0] = ADDR(DuelPointer_Vtable);
    Duel_Pointer = (uint32_t)self->pointer;
    CALL(PhaseButtons_Construct, self->phase_bar, 0);
    CALL(AttackDisplay_Construct, self->attack);
    CALL(HelpTip_Construct, self->help);
    CALL(ObjectList_Construct, self->place_marks);
    FIELD(uint32_t, self->place_marks, 0x0) = ADDR(PlaceMarks_Vtable);
    PlaceMarks_Instance = (PlaceMarks *)self->place_marks;
    CALL(ObjectList_Construct, self->chain_marks);
    FIELD(uint32_t, self->chain_marks, 0x0) = ADDR(ChainMarks_Vtable);
    ChainMarks_Instance = (ChainMarks *)self->chain_marks;

    CALL(Duel_Init, (uint32_t)&self->duel, Duel_SetupSeat, Duel_SetupOrder, Duel_Seed);
    self->popup.obj = 0;
    self->popup.vtbl = ADDR(PopupRef_Vtable);
    self->popup.next = NULL;
    self->popup.prev = NULL;

    uint32_t map_key[2];
    uint32_t map_entry;
    map_key[0] = ORIG_STACK(uint32_t, 0x1c);
    map_key[1] = ORIG_STACK(uint32_t, 0x20);
    uint8_t *overlays = (uint8_t *)&self->overlays_vtbl;
    CALL(Vector_Construct, overlays + 4);
    FIELD(uint32_t, overlays, 0x0) = ADDR(ObjectList_Vtable);
    map_entry = (uint32_t)overlays;
    CALL(Map_InsertObjectList, (uint8_t *)ADDR(ObjectList_Set), map_key, &map_entry);

    self->tutorial.obj = 0;
    self->tutorial.vtbl = ADDR(TutorialRef_Vtable);
    self->tutorial.next = NULL;
    self->tutorial.prev = NULL;

    self->vtbl = ADDR(DuelField_Vtable);
    uint32_t phase_buttons = Phase_Buttons;
    uint32_t setup_order = Duel_SetupOrder;
    FIELD(uint32_t, (uint8_t *)phase_buttons, 0x144) = setup_order;

    return (uint8_t *)self;
}
