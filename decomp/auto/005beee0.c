#include "../types/cursor.h"

/* reads the mouse and the keys of this frame into Input_Pressed and Input_Held */
GAME_FN(0x5beee0, CDECLCALL, void, Input_Update, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t duel = Duel_Pointer;
    uint32_t game = (uint32_t)Game_Instance;
    uint32_t mouse = game + 0x248;
    uint32_t keys = game + 0x410;
    uint32_t card_view = Cursor_CardObject;
    uint32_t pressed = 0;

    *(volatile uint32_t *)(frame + 0x1c) = duel;
    *(volatile uint8_t *)(frame + 0x12) = 0;
    *(volatile uint8_t *)(frame + 0x13) = 0;
    *(volatile uint32_t *)(frame + 0x14) = 0;
    *(volatile uint32_t *)(frame + 0x18) = 0;

    {
        uint32_t methods = *(volatile uint32_t *)mouse;
        uint32_t get_clicks = *(volatile uint32_t *)(methods + 0x14);
        CALL_THIS(get_clicks, mouse, frame + 0x12, frame + 0x13);
    }

    if (card_view != 0) {
        uint32_t found = CALL(CardView_GetSpot, card_view, frame + 0x14);
        *(volatile uint16_t *)(frame + 0x14) = *(volatile uint16_t *)found;
        uint32_t spot = *(volatile uint32_t *)(frame + 0x14) & 0xffff;
        Cursor_Player = spot & 1;
        Cursor_Index = (spot >> 6) & 0xff;
        Cursor_Place = (spot >> 1) & 0x1f;
        ((volatile uint8_t *)duel)[4] = 1;
    } else {
        uint32_t methods = *(volatile uint32_t *)mouse;
        uint32_t get_position = *(volatile uint32_t *)(methods + 4);
        CALL_THIS(get_position, mouse, frame + 0x24, frame + 0x20);
        uint32_t x = *(volatile uint32_t *)(frame + 0x24);
        uint32_t y = *(volatile uint32_t *)(frame + 0x20);
        uint32_t under = CALL(Place_FromScreenPoint, x, y);
        if ((int32_t)under >= 0) {
            Cursor_Player = under & 0xff;
            uint16_t high = (uint16_t)under >> 8;
            uint32_t place = high & 0xff;
            if (place < 10) {
                Cursor_Place = place / 5 * 5;
                Cursor_Index = place % 5;
            } else {
                Cursor_Place = place;
                Cursor_Index = 0;
            }
            pressed = *(volatile uint32_t *)(frame + 0x14);
        }
        ((volatile uint8_t *)duel)[4] = 0;
    }

    if (*(volatile uint8_t *)(frame + 0x12) != 0) {
        *(volatile uint32_t *)(frame + 0x14) = INPUT_CLICK;
        pressed = *(volatile uint32_t *)(frame + 0x14);
    }

    {
        uint32_t methods = *(volatile uint32_t *)mouse;
        uint32_t is_right_click = *(volatile uint32_t *)(methods + 0x34);
        if ((uint8_t)CALL_THIS(is_right_click, mouse))
            pressed |= INPUT_RIGHT_CLICK;
    }

    if ((uint8_t)CALL(Keys_IsPressed, keys, 0))
        pressed |= INPUT_CANCEL_KEY;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 1))
        pressed |= INPUT_UP;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 2))
        pressed |= INPUT_DOWN;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 3))
        pressed |= INPUT_LEFT;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 4))
        pressed |= INPUT_RIGHT;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 5))
        pressed |= INPUT_SPACE;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 6))
        pressed |= INPUT_CONFIRM_KEY;
    for (int32_t i = 0; i < 12; i++) {
        if ((uint8_t)CALL(Keys_IsPressed, keys, i + 7))
            pressed |= 0x10000u << (i & 31);
    }
    if ((uint8_t)CALL(Keys_IsPressed, keys, 0x13))
        pressed |= INPUT_NEXT_ACTION;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 0x14))
        pressed |= INPUT_RIGHT_CLICK;

    Input_Pressed = pressed;

    if ((uint8_t)CALL(Keys_IsHeld, keys, 0))
        *(volatile uint32_t *)(frame + 0x18) = INPUT_CANCEL_KEY;
    uint8_t up = (uint8_t)CALL(Keys_IsHeld, keys, 1);
    uint32_t held = *(volatile uint32_t *)(frame + 0x18);
    if (up)
        held |= INPUT_UP;
    if ((uint8_t)CALL(Keys_IsHeld, keys, 2))
        held |= INPUT_DOWN;
    if ((uint8_t)CALL(Keys_IsHeld, keys, 3))
        held |= INPUT_LEFT;
    if ((uint8_t)CALL(Keys_IsHeld, keys, 4))
        held |= INPUT_RIGHT;
    if ((uint8_t)CALL(Keys_IsHeld, keys, 5))
        held |= INPUT_SPACE;
    if ((uint8_t)CALL(Keys_IsHeld, keys, 6))
        held |= INPUT_CONFIRM_KEY;
    GAME_VAR(uint16_t, ADDR(Input_Held)) = (uint16_t)held;
}
