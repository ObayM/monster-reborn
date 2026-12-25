#include "../cards.h"

/* asks for the target of a card's effect: a message, yes or no, picking it on the table, and then the effect on it. 1 when it's over */
#define TARGET_STEP Chain_AskStep               /* 0x80: with a card */
#define TARGET_CARD ((uint8_t *)ADDR(Chain_AnswerCard))       /* like the cards whose effect is running */
#define MENU Menu_State
#define WHERE Menu_Place
#define INDEX GAME_VAR(uint8_t, ADDR(Menu_Index))
#define STEP_BY(n) (TARGET_STEP = (TARGET_STEP & ~0x7f) | ((TARGET_STEP + (n)) & 0x7f))

/* asks whether to chain a card to the one just played, lets the player pick it and puts it on the chain. 1 when it's over */
GAME_FN(0x5986a0, CDECLCALL, uint32_t, Chain_Ask, (void))
{
    char line[0x100];
    uint32_t with_card = TARGET_STEP & 0x80, cursor_player, cursor_place, cursor_index, player, place;
    uint16_t *card = with_card ? (uint16_t *)ADDR(Chain_AnsweredCard) : 0, id;
    switch (TARGET_STEP & 0x7f) {
    case 0:
        if (with_card) {
            uint32_t text = TYPE(*card) < TYPE_TRAP ? 7 : 8;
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
        if (!CALL(Cursor_IsOnCard) || GAME_VAR(uint8_t, ADDR(Input_Pressed)) & 2) {
            MENU &= ~1;
            Menu_Cursor &= 0xff00;
            CALL(Pointer_HideAction);
            if (CANCELLED) TARGET_STEP &= 0xff80;
            return 0;
        }
        if (!CALL(Cursor_HasMoved) && MENU & 1) CALL(Menu_Step);
        else {
            cursor_player = Cursor_Player;
            cursor_place = Cursor_Place;
            cursor_index = Cursor_Index;
            uint16_t clicked = CALL(Cursor_GetCard);
            if (cursor_place >= PLACE_FUSION && cursor_place <= PLACE_BANISHED
                || (!cursor_place || cursor_place == PLACE_SPELL || cursor_place == PLACE_FIELD
                    || cursor_place == PLACE_HAND) && clicked && (uint16_t)CALL(Cursor_GetCard)) {
                Menu_Cursor &= 0xff00;
                uint16_t can = TARGET_STEP & 0x80
                    ? CALL(Chain_GetActions, card, cursor_player, cursor_place, cursor_index)
                    : CALL(Chain_CardActions, TARGET_CARD, cursor_player, cursor_place, cursor_index);
                Menu_Actions = can;
                MENU = (MENU & ~1) | (can != 0);
            }
            CALL(Cursor_Remember);
            if (MENU & 1) CALL(Menu_Step);
            else { Menu_Cursor &= 0xff00; CALL(Pointer_HideAction); }
        }
        if (!(MENU & 2)) return 0;
        break;
    case 3:
        if ((MENU & 0x78) == (MENU_VIEW_PILE << 3)) {
            player = WHERE >> 8 & 1, place = WHERE >> 9;
            CALL(CardViews_FlashPile, player, place);
            CALL(Selection_Open, WHERE >> 8 & 1, (WHERE >> 9) - 11, -1, WHERE >> 9, player, place);
            MENU &= ~2;
            STEP_BY(-1);
            return 0;
        }
        MENU &= ~2;
        if (with_card) CALL(Event_Post, (WHERE & 0xff00) << 7 | EVENT_CHAIN_VOICE, 0, 0, 0);
        CALL(MemZero, TARGET_CARD, 0x14);
        EFFECT_AT(TARGET_CARD) = (EFFECT_AT(TARGET_CARD) & ~0x3f) | (WHERE >> 8 & 1) | (((WHERE >> 9) + INDEX) & 0x1f) << 1;
        uint8_t *picked = PLACE(EFFECT_AT(TARGET_CARD), EFFECT_AT(TARGET_CARD) >> 1 & 0x1f);
        EFFECT_ID(TARGET_CARD) = ID(picked);
        EFFECT_AT(TARGET_CARD) = (EFFECT_AT(TARGET_CARD) & ~0x3000) | 0x1000;
        FIELD(uint16_t, TARGET_CARD, 4) = (FIELD(uint16_t, TARGET_CARD, 4) & ~0x1fe0) | SERIAL(CARD(picked)) << 5;
        place = INDEX + (WHERE >> 9);
        if (!(PLACE(WHERE >> 8, place)[6] & 2)) {
            EFFECT_AT(TARGET_CARD) &= ~0x3000;
            CALL(Event_Post, (WHERE & 0xff01) << 7 | EVENT_USE_SET_CARD, place, 0, 0);
        }
        break;
    case 4:
        CALL(Chain_SendAnswer, TARGET_CARD, card, 0);
        /* the answer is sent, the question is over */
    default:
        return 1;
    }
    STEP_BY(1);
    return 0;
}
