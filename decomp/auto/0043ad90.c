#include "../types/card_view.h"
#include "../types/duel_list.h"
#include "../types/keys.h"

/* Handles a pointer event on the card list: scrolling, picking and unpicking cards, and closing */
GAME_FN(0x43ad90, THISCALL, void, DuelList_HandleInput, (DuelList *list, void *input)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t pos = 0;
    CardView *card;
    int32_t slot;

    /* the event's class has no struct in the headers; 0x04 gets the two coordinates the hit tests read back */
    VCALL(input, 0x04, frame + 0x14, frame + 0x10);

    if ((uint8_t)VCALL(list, POPUP_HIT_TEST) == 0)
        goto cancel;

    int32_t wheel = (int32_t)VCALL(input, 0x44);
    VCALL(input, 0x48);
    if (wheel < 0) {
        if (list->scroll.shown) {
            int32_t value = list->scroll.value;
            list->scroll.value = value + (value < list->scroll.maximum);
        }
        CALL(DuelField_ResetHover);
    } else if (wheel > 0) {
        if (list->scroll.shown) {
            int32_t value = list->scroll.value;
            list->scroll.value = value - (value > list->scroll.minimum);
        }
        CALL(DuelField_ResetHover);
    }

    for (slot = 0; ; slot++) {
        if (slot >= 5)
            goto cancel;
        card = list->slots[slot].obj;
        if (card != NULL) {
            uint32_t x = *(uint32_t *)(frame + 0x14);
            uint32_t y = *(uint32_t *)(frame + 0x10);
            if ((uint8_t)VCALL(card, CARDVIEW_CONTAINS, x, y) != 0)
                break;
        }
    }

    card = list->slots[slot].obj;
    Cursor_CardObject = (uint32_t)card;
    list->selected_slot = slot;
    pos = VCALL(&list->scroll, 0x2c) + (uint32_t)slot;

    int32_t kind = list->kind;
    if (kind <= 6) {
        if (kind < 6)
            goto cancel;
        goto pick_one;              /* every card in the list is the same, pick one */
    }
    if (kind >= 0x28)
        goto pick_one;              /* the lists of names to declare */

    /* a list of cards to number in the order they are wanted */
    if ((int32_t)CALL(Selection_GetNumber, pos) != 0) {
        if ((uint8_t)VCALL(input, 0x2c) != 0 ||
            (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
            int32_t old_number = (int32_t)CALL(Selection_GetNumber, pos);
            CALL(Selection_SetNumber, pos, 0);
            int32_t count = (int32_t)CALL(DuelList_GetCount, list);
            for (int32_t index = 0; index < count; index++) {
                int32_t number = (int32_t)CALL(Selection_GetNumber, (uint32_t)index);
                if (number > old_number) {
                    number = (int32_t)CALL(Selection_GetNumber, (uint32_t)index);
                    CALL(Selection_SetNumber, (uint32_t)index, (uint32_t)(number - 1));
                }
                count = (int32_t)CALL(DuelList_GetCount, list);
            }
            list->unknown_1bc = list->unknown_1bc - 1;
            VCALL(input, 0x18);
            return;
        }
        goto cancel;
    }

    CALL(CardView_EnableHoverGlow);
    if ((uint8_t)VCALL(input, 0x2c) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
        kind = list->kind;
        int32_t wanted = kind - 6;
        if (kind >= 0x17)
            wanted = kind - 0x17;
        card = list->slots[slot].obj;
        card->effect = 1;
        card->effect_timer = 0x100;
        list->unknown_1bc = list->unknown_1bc + 1;
        CALL(Selection_SetNumber, pos, list->unknown_1bc);
        int32_t picked = (int32_t)CALL(Selection_GetCount);
        int32_t needed;
        if (wanted < picked)
            needed = wanted;
        else
            needed = (int32_t)CALL(Selection_GetCount);
        uint32_t shown = list->unknown_1bc;
        if ((int32_t)shown >= needed)
            VCALL(list, DUEL_LIST_CHOOSE, shown);
        VCALL(input, 0x18);
        return;
    }
    goto cancel;

pick_one:
    CALL(CardView_EnableHoverGlow);
    if ((uint8_t)VCALL(input, 0x2c) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
        card = list->slots[slot].obj;
        card->effect = 1;
        card->effect_timer = 0x100;
        VCALL(list, DUEL_LIST_CHOOSE, pos);
        CALL(Selection_Pick, pos);
        list->unknown_1bc = list->unknown_1bc + 1;
        CALL(Selection_SetNumber, pos, list->unknown_1bc);
        VCALL(input, 0x18);
        return;
    }

cancel:
    if ((uint8_t)VCALL(input, 0x34) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CANCEL) != 0) {
        kind = list->kind;
        if (kind <= 5) {
            CALL(Popup_Close, list, 0);
            VCALL(input, 0x18);
            return;
        }
        if (kind > 0x17 && kind < 0x28) {
            uint32_t shown = list->unknown_1bc;
            if (shown != 0) {
                VCALL(list, DUEL_LIST_CHOOSE, shown);
                VCALL(input, 0x18);
            }
        }
    }
}
