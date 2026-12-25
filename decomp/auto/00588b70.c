#include "../cards.h"

/* Ultimate Offering: while its card still lies where it was played, let the player mark a monster
 * in their hand and, once one is marked, ask for the tributes it needs */
GAME_FN(0x588b70, CDECLCALL, uint16_t, Run_UltimateOffering, (Effect *effect, uint32_t unused)) {
    uint16_t from;
    uint32_t place_offset;
    uint32_t table_card;

    if (effect->negated)
        return 0;

    from = effect->from;
    place_offset = ((((uint32_t)from >> 1) & 0x1f) * 0x90) + (((uint32_t)from & 1) * 0xd44);
    table_card = GAME_VAR(uint32_t, ADDR(Place_Card) + place_offset) & 0xfff;
    if ((uint16_t)table_card != effect->id)
        return 0;

    if (Duel_Flags & 1)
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

    if (GAME_VAR(uint8_t, ADDR(Menu_State)) & 2)
        goto summoning;

    if (CALL(Cursor_IsOnCard) == 0) {
        uint32_t pressed = Input_Pressed;
        Menu_State &= 0xfffe;
        if (pressed & 0x102) {
            CALL(Pointer_HideAction);
            return 0x80;
        }
    } else {
        if (CALL(Cursor_HasMoved) != 0 || (GAME_VAR(uint8_t, ADDR(Menu_State)) & 1) == 0) {
            CALL(Pointer_HideAction);
            Menu_Cursor &= 0xff00;
            if (Cursor_Player == (uint32_t)(FIELD(uint8_t, effect, 2) & 1) &&
                Cursor_Place == PLACE_HAND) {
                uint32_t cursor_card = CALL(Cursor_GetCard);
                uint32_t allowed = CALL(Summon_CheckNormal, (uint32_t)(FIELD(uint8_t, effect, 2) & 1), cursor_card);
                uint32_t toggle;
                Menu_Actions = (uint16_t)allowed;
                toggle = (((uint16_t)allowed != 0) ? 1u : 0u) ^ (uint32_t)(Menu_State & 0xff);
                toggle &= 1;
                Menu_State ^= (uint16_t)toggle;
            }
        }
        CALL(Cursor_Remember);
    }

    if (GAME_VAR(uint8_t, ADDR(Menu_State)) & 1) {
        CALL(Menu_Step);
    } else {
        Menu_Cursor &= 0xff00;
        CALL(Pointer_HideAction);
    }
    if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 2) == 0)
        return 0x7e;

summoning:
    {
        uint32_t marks = GAME_VAR(uint8_t, ADDR(Menu_State)) & 0x78;
        uint32_t no_marks = (marks == 0) ? 1u : 0u;
        if (CALL(Menu_StepSummon, no_marks, 0, 0) != 0)
            return 0;
        if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 2) == 0)
            Menu_State &= 0xfffe;
    }
    return 0x7e;
}
