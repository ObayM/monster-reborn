#include "../types/cursor.h"

/* Tributes one of the effect's target monsters: the computer picks one itself, the player clicks one. */
GAME_FN(0x57d560, CDECLCALL, uint32_t, Cost_CrushCard, (Effect *effect)) {
    uint32_t seats = *(volatile uint8_t *)&Duel_Seats;
    uint32_t player = FIELD(volatile uint8_t, effect, 2) & 1;
    if (((seats >> 1) >> player) & 1) {
        for (uint32_t other = 0; other < 2; other++) {
            uint32_t target = (FIELD(volatile uint8_t, effect, 2) & 1) ^ other;
            for (uint32_t place = 0; place < 5; place++) {
                if (CALL(Effect_IsTarget, effect, target, place)) {
                    CALL(Place_Tribute, target, place);
                    return 1;
                }
            }
        }
        return 0;
    }

    uint32_t raw = *(volatile uint32_t *)&Ask_CostStep;
    uint32_t step = (raw & 0xffff) >> 8;
    if (step == 0) {
        CALL(Dialog_SetText, 0x11);
        raw = *(volatile uint32_t *)&Ask_CostStep;
        uint32_t high = (raw & 0xff00) + 0x100;
        uint32_t low = raw & 0xff;
        Ask_CostStep = (uint16_t)(high ^ low);
        return 0;
    }
    if (step == 1) {
        if (CALL(Pick_ClickedOn, 0xf000f0)) {
            uint32_t place = *(volatile uint32_t *)&Cursor_Place;
            uint32_t index = *(volatile uint32_t *)&Cursor_Index;
            uint32_t owner = *(volatile uint32_t *)&Cursor_Player;
            uint32_t spot = index + place;
            if (CALL(Effect_IsTarget, effect, owner, spot)) {
                if (CALL(Pick_IsConfirmed)) {
                    CALL(Place_Tribute, owner, spot);
                    return 1;
                }
            }
        }
        if ((*(volatile uint32_t *)&Input_Pressed & INPUT_CANCEL) != 0) {
            raw = *(volatile uint32_t *)&Ask_CostStep;
            uint32_t low = ~raw & 0xff;
            uint32_t high = (raw & 0xff00) - 1;
            Ask_CostStep = (uint16_t)(low ^ high);
        }
    }
    return 0;
}
