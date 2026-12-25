#include "../decomp.h"

/* validates a device/state descriptor and posts hardware events when the global state is 0x7f */
GAME_FN(0x5889a0, CDECLCALL, uint16_t, sub_5889a0, (uint8_t *param)) {
    if (param[4] & 4)
        return 0;
    uint16_t w2 = *(const uint16_t *)(param + 2);
    if (((param[6] ^ (uint8_t)w2) & 1) == 0)
        return 0;
    uint32_t sel = 1u - (uint32_t)(w2 & 1);
    if (*(const uint8_t *)(Player_HandCount + sel * 3396u) == 0)
        return 0;
    uint32_t st = GAME_VAR(uint8_t, Ask_RunStep);
    if (st == 0x7f) {
        if (CALL(Pick_ClickedOn, 0x10000u) == 0)
            return 0x7f;
        uint32_t r = CALL(Pick_IsConfirmed);
        if (r == 0)
            return 0x7f;
        uint32_t up = r & 0xFFFF0000u;
        uint32_t p1 = up | ((uint32_t)(*(const uint16_t *)(param + 2) & 1) << 15) | 8u;
        uint32_t p2 = (uint32_t)*(const uint16_t *)Cursor_Player;
        uint32_t p3 = up | (uint32_t)*(const uint8_t *)Cursor_Place
                         | ((uint32_t)*(const uint8_t *)Cursor_Index << 8);
        CALL(Event_Post, p1, p2, p3, 0u);

        uint32_t a = GAME_VAR(uint32_t, Cursor_Player);
        uint32_t b = GAME_VAR(uint32_t, Cursor_Place);
        uint32_t c = GAME_VAR(uint32_t, Cursor_Index);
        r = CALL(sub_570230, a, b, c);
        CALL(Event_ShowFlip, 1u - (uint32_t)(param[2] & 1), r);

        a = GAME_VAR(uint32_t, Cursor_Player);
        b = GAME_VAR(uint32_t, Cursor_Place);
        c = GAME_VAR(uint32_t, Cursor_Index);
        r = CALL(sub_570230, a, b, c);
        r = CALL(Card_Kind, r);

        uint32_t bit = (uint32_t)(param[2] & 1);
        uint32_t e1 = ((1u - bit) ? 0x8000u : 0u) | 0x1fu;
        CALL(Event_Post, e1, r, (uint32_t)(uint16_t)c, 0);
        return 0;
    }
    if (st == 0x80) {
        CALL(Dialog_SetText, 0xf4u);
        return 0x7f;
    }
    return 0;
}
