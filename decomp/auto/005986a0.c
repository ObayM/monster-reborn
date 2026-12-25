#include "../cards.h"

/* asks for the target of a card's effect: a message, yes or no, picking it on the table, and then the effect on it. 1 when it's over */
#define TARGET_STEP GAME_VAR(uint16_t, Chain_AskStep)   /* 0x80: with a card */
#define TARGET_CARD ((uint8_t *)0xa55d14)          /* like the cards whose effect is running */
#define MENU GAME_VAR(uint16_t, Menu_State)
#define WHERE GAME_VAR(uint16_t, Menu_Place)
#define INDEX GAME_VAR(uint8_t, Menu_Index)
#define STEP_BY(n) (TARGET_STEP = (TARGET_STEP & ~0x7f) | ((TARGET_STEP + (n)) & 0x7f))
/* asks whether to chain a card to the one just played, lets the player pick it and puts it on the chain. 1 when it's over */
GAME_FN(0x5986a0, CDECLCALL, uint32_t, Chain_Ask, (void))
{
    char line[0x100];
    uint32_t with = TARGET_STEP & 0x80, x, y, extra, player, place;
    uint16_t *card = with ? (uint16_t *)Chain_AnsweredCard : 0, id;
    switch (TARGET_STEP & 0x7f) {
    case 0:
        if (with) {
            uint32_t text = TYPE(*card) < 0x15 ? 7 : 8;
            id = *card;
            CALL(Format_ExpandString, line, text, CALL(Card_Name, id), id);
        } else CALL(Chain_DescribeTrigger, line);
        SHOW(line);
        CALL(Dialog_SetKind, 1, 0, line);
        break;
    case 1:
        if (!ANSWER) { CALL(Net_SendWords, 0xf055, 0, 0, 0); return 1; }
        MENU &= ~3;
        break;
    case 2:
        if (!CALL(Cursor_IsOnCard) || GAME_VAR(uint8_t, Input_Pressed) & 2) {
            MENU &= ~1;
            GAME_VAR(uint16_t, Menu_Cursor) &= 0xff00;
            CALL(Pointer_HideAction);
            if (CANCELLED) TARGET_STEP &= 0xff80;
            return 0;
        }
        if (!CALL(Cursor_HasMoved) && MENU & 1) CALL(Menu_Step);
        else {
            x = GAME_VAR(uint32_t, Cursor_Player), y = GAME_VAR(uint32_t, Cursor_Place), extra = GAME_VAR(uint32_t, Cursor_Index);
            uint16_t clicked = CALL(Cursor_GetCard);
            if (y >= 12 && y <= 15 || (!y || y == 5 || y == 10 || y == 11) && clicked && (uint16_t)CALL(Cursor_GetCard)) {
                GAME_VAR(uint16_t, Menu_Cursor) &= 0xff00;
                uint16_t can = TARGET_STEP & 0x80 ? CALL(Chain_GetActions, card, x, y, extra) : CALL(Chain_CardActions, TARGET_CARD, x, y, extra);
                GAME_VAR(uint16_t, Menu_Actions) = can;
                MENU = (MENU & ~1) | (can != 0);
            }
            CALL(Cursor_Remember);
            if (MENU & 1) CALL(Menu_Step);
            else { GAME_VAR(uint16_t, Menu_Cursor) &= 0xff00; CALL(Pointer_HideAction); }
        }
        if (!(MENU & 2)) return 0;
        break;
    case 3:
        if ((MENU & 0x78) == 0x60) {
            player = WHERE >> 8 & 1, place = WHERE >> 9;
            CALL(sub_41cea0, player, place);
            CALL(Selection_Open, WHERE >> 8 & 1, (WHERE >> 9) - 11, -1, WHERE >> 9, player, place);
            MENU &= ~2;
            STEP_BY(-1);
            return 0;
        }
        MENU &= ~2;
        if (with) CALL(Event_Post, (WHERE & 0xff00) << 7 | 7, 0, 0, 0);
        CALL(MemZero, TARGET_CARD, 0x14);
        EFFECT_AT(TARGET_CARD) = (EFFECT_AT(TARGET_CARD) & ~0x3f) | (WHERE >> 8 & 1) | (((WHERE >> 9) + INDEX) & 0x1f) << 1;
        uint8_t *at = PLACE(EFFECT_AT(TARGET_CARD), EFFECT_AT(TARGET_CARD) >> 1 & 0x1f);
        EFFECT_ID(TARGET_CARD) = ID(at);
        EFFECT_AT(TARGET_CARD) = (EFFECT_AT(TARGET_CARD) & ~0x3000) | 0x1000;
        FIELD(uint16_t, TARGET_CARD, 4) = (FIELD(uint16_t, TARGET_CARD, 4) & ~0x1fe0) | SERIAL(CARD(at)) << 5;
        place = INDEX + (WHERE >> 9);
        if (!(PLACE(WHERE >> 8, place)[6] & 2)) {
            EFFECT_AT(TARGET_CARD) &= ~0x3000;
            CALL(Event_Post, (WHERE & 0xff01) << 7 | 0x91, place, 0, 0);
        }
        break;
    case 4: CALL(Chain_SendAnswer, TARGET_CARD, card, 0);
    default: return 1;
    }
    STEP_BY(1);
    return 0;
}
