#include "../types/duel.h"

#define MENU_STATE_BYTE GAME_VAR(uint8_t, ADDR(Menu_State))

/* Ultimate Offering: while its card still lies where it was played, let the player mark a monster
 * in their hand and, once one is marked, ask for the tributes it needs */
GAME_FN(0x588b70, CDECLCALL, uint16_t, Run_UltimateOffering, (Effect *effect, uint32_t unused)) {
    if (effect->negated)
        return 0;

    uint16_t from = effect->from;
    uint32_t offset = ((from >> 1) & 0x1f) * sizeof(Place) + (from & 1) * sizeof(Player);
    if ((uint16_t)(GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0xfff) != effect->id)
        return 0;

    if (Duel_Flags & 1)     /* a fight is being worked out */
        return 0;

    if (effect->targets[0] == 0)
        return 0;

    switch (Ask_RunStep) {
    case 0x7e:      /* waiting for the player to choose a card */
        break;

    case 0x80:      /* ask whether the card may be summoned, and show the question */
        if (CALL(CanUse_UltimateOffering, effect, unused, 0) != 2)
            return 0;
        CALL(Dialog_SetText, 0x27);
        Menu_State &= 0xfffc;
        Menu_Cursor &= 0xff00;
        return 0x7e;

    default:
        return 0;
    }

    /* bit 1 of Menu_State: a card is picked */
    if ((MENU_STATE_BYTE & 2) == 0) {
        if (CALL(Cursor_IsOnCard) == 0) {
            uint32_t pressed = Input_Pressed;
            Menu_State &= 0xfffe;
            if (pressed & 0x102) {
                CALL(Pointer_HideAction);
                return 0x80;
            }
        } else {
            if (CALL(Cursor_HasMoved) != 0 || (MENU_STATE_BYTE & 1) == 0) {
                CALL(Pointer_HideAction);
                Menu_Cursor &= 0xff00;
                if (Cursor_Player == effect->player && Cursor_Place == PLACE_HAND) {
                    uint32_t card = CALL(Cursor_GetCard);
                    uint32_t actions = CALL(Summon_CheckNormal, FIELD(uint8_t, effect, 2) & 1, card);
                    Menu_Actions = actions;
                    /* the menu is open if there is something to do */
                    uint32_t toggle = ((uint16_t)actions != 0 ? 1u : 0u) ^ (Menu_State & 0xff);
                    toggle &= 1;
                    Menu_State ^= toggle;
                }
            }
            CALL(Cursor_Remember);
        }

        if (MENU_STATE_BYTE & 1) {
            CALL(Menu_Step);
        } else {
            Menu_Cursor &= 0xff00;
            CALL(Pointer_HideAction);
        }
        if ((MENU_STATE_BYTE & 2) == 0)
            return 0x7e;
    }

    uint32_t marks = MENU_STATE_BYTE & 0x78;
    if (CALL(Menu_StepSummon, marks == 0, 0, 0) != 0)
        return 0;
    if ((MENU_STATE_BYTE & 2) == 0)
        Menu_State &= 0xfffe;
    return 0x7e;
}
