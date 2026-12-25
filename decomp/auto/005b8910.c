#include "../types/cursor.h"

/* Menu_State and Menu_Cursor are read 32 bits at a time and written 16 */
#define MENU_STATE_NOW GAME_VAR(uint32_t, ADDR(Menu_State))

/* Menu_State bits 3 to 6 are the picked action, state is what the other bits are taken from */
static void SetMenuAction(uint32_t action, uint32_t state) {
    Menu_State = (uint16_t)(((action & 0xf) << 3) | (state & 0xff87));
}

/* counts up Menu_Cursor's low byte, the step of the menu */
static void NextMenuStep(void) {
    uint32_t cursor = GAME_VAR(uint32_t, ADDR(Menu_Cursor));
    uint8_t step = GAME_VAR(uint8_t, ADDR(Menu_Cursor));
    Menu_Cursor ^= (uint16_t)(((cursor + 1) ^ step) & 0xff);
}

static int PileViewPicked(void) {
    return (GAME_VAR(uint8_t, ADDR(Menu_State)) & 0x78) == MENU_VIEW_PILE << 3;
}

/* Menu_ActionOrder has 13 entries and ends where Deck_StarterRecipe begins.
 * The menu of a card: picks its first action, steps through the others on a click and takes the one confirmed */
GAME_FN(0x5b8910, CDECLCALL, uint32_t, Menu_Step, (void)) {
    uint16_t actions = Menu_Actions;
    uint32_t *order = (uint32_t *)ADDR(Menu_ActionOrder);

    if (actions == 0) {
        Menu_State &= 0xfffe;
        Menu_Cursor &= 0xff00;
        CALL(Pointer_HideAction);
        return 0;
    }

    uint32_t step = GAME_VAR(uint32_t, ADDR(Menu_Cursor)) & 0xff;
    if (step == 0) {
        Cursor_WasMoved &= 0xfffe;
        SetMenuAction(order[0], MENU_STATE_NOW);
        int first = 0;
        int found = 0;
        uint32_t *entry = order;
        do {
            if (actions & 1u << (*entry & 31)) {
                found = 1;
                break;
            }
            entry++;
            first++;
        } while ((uint32_t)entry < ADDR(Deck_StarterRecipe));
        if (found)
            SetMenuAction(order[first], MENU_STATE_NOW);
        CALL(Cursor_Remember);
        if (PileViewPicked())
            CALL(Pointer_HideAction);
        else
            CALL(Pointer_ShowAction, (MENU_STATE_NOW >> 3) & 0xf);
        NextMenuStep();
        return 0;
    }
    if (step != 1) {
        Menu_State &= 0xfffe;
        Menu_Cursor &= 0xff00;
        return 0;
    }

    uint16_t card = (uint16_t)CALL(Cursor_GetCard);
    uint32_t pressed = Input_Pressed;
    if (card != 0 && (pressed & INPUT_RIGHT_CLICK)) {
        pressed = (pressed & ~INPUT_RIGHT_CLICK) | INPUT_NEXT_ACTION;
        Input_Pressed = pressed;
    }
    if (pressed & INPUT_NEXT_ACTION) {
        uint32_t state = MENU_STATE_NOW;
        uint32_t current = (state >> 3) & 0xf;
        uint32_t *entry = order;
        int next = 0;
        do {
            if (current == *entry)
                break;
            entry++;
            next++;
        } while ((uint32_t)entry < ADDR(Deck_StarterRecipe));
        next++;
        if (next < 26) {
            do {
                uint32_t open = Menu_Actions;
                int i = next % 13;
                if (open & 1u << (order[i] & 31)) {
                    SetMenuAction(order[next % 13], state);
                    state = MENU_STATE_NOW;
                    break;
                }
                next++;
            } while (next < 26);
        }
        if (PileViewPicked())
            CALL(Pointer_HideAction);
        else
            CALL(Pointer_ShowAction, (state >> 3) & 0xf);
        CALL(Sound_PlayMenu, 0);
    }
    if (!CALL(Pick_IsConfirmed))
        return 0;

    GAME_VAR(uint8_t, ADDR(Menu_State)) |= 2;
    Menu_Cursor &= 0xff;
    card = (uint16_t)CALL(Cursor_GetCard);
    uint32_t cursor_index = Cursor_Index;
    uint32_t cursor_place = Cursor_Place;
    Menu_Card = card;
    Card *first = (Card *)CALL(Card_At, Cursor_Player, cursor_place, cursor_index);
    cursor_index = Cursor_Index;
    cursor_place = Cursor_Place;
    Card *second = (Card *)CALL(Card_At, Cursor_Player, cursor_place, cursor_index);

    /* Card_Serial, the two halves from two lookups of the card */
    uint8_t old_index = GAME_VAR(uint8_t, ADDR(Menu_Index));
    uint32_t serial = second->owner + first->copy * 2;
    Menu_Serial ^= (uint16_t)(uint8_t)((uint8_t)serial ^ GAME_VAR(uint8_t, ADDR(Menu_Serial)));

    uint8_t row = (uint8_t)(GAME_VAR(uint8_t, ADDR(Cursor_Place)) << 1) | (GAME_VAR(uint8_t, ADDR(Cursor_Player)) & 1);
    uint16_t spot = (uint16_t)((row << 8) | GAME_VAR(uint8_t, ADDR(Menu_Place)));
    uint8_t index_change = GAME_VAR(uint8_t, ADDR(Cursor_Index)) ^ old_index;
    uint8_t old_step = GAME_VAR(uint8_t, ADDR(Menu_Cursor));
    Menu_Place = spot;
    uint32_t cursor = GAME_VAR(uint32_t, ADDR(Menu_Cursor));
    Menu_Index ^= (uint16_t)index_change;
    Menu_Cursor ^= (uint16_t)(((cursor + 1) ^ old_step) & 0xff);
    CALL(Sound_PlayMenu, 1);
    CALL(Pointer_HideAction);
    return 1;
}
