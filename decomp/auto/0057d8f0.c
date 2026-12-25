#include "../types/duel.h"

/* Multiply's cost is a tribute: the computer picks one by itself, a player picks a monster on the table */
GAME_FN(0x57d8f0, CDECLCALL, uint32_t, Cost_Multiply, (Effect *effect)) {
    uint32_t step = Ask_CostStep >> 8;

    if (step == 0) {
        uint32_t computer = ((uint32_t)Duel_Seats >> 1) & 3;
        uint32_t side = ((uint32_t)FIELD(volatile uint8_t, effect, 2)) & 1;

        if ((computer >> (side & 31)) & 1) {
            for (uint32_t round = 0; round < 2; round++) {
                uint32_t player = (((uint32_t)FIELD(volatile uint8_t, effect, 2)) & 1) ^ (round == 0 ? 1u : 0u);
                for (uint32_t place = 0; place <= 4; place++) {
                    if (CALL(Effect_IsTarget, effect, player, place) != 0) {
                        CALL(Place_Tribute, player, place);
                        return 1;
                    }
                }
            }
            return 1;
        }

        uint8_t text[0x200] = {0};
        uint32_t card = CALL(Card_FromKind, KIND_KURIBOH);
        uint32_t name = CALL(Card_Name, card);
        CALL(Format_ExpandString, text, 0x13, name);
        CALL(Dialog_SetText, text);

        uint16_t old = Ask_CostStep;
        Ask_CostStep = (uint16_t)(((old & 0xff00u) + 0x100u) ^ (old & 0xffu));
        return 0;
    }

    if (step == 1) {
        if (CALL(Pick_ClickedOn, 0xe000e0) != 0) {
            uint32_t player = Cursor_Player;
            uint32_t spot = Cursor_Index + Cursor_Place;
            if (CALL(Effect_IsTarget, effect, player, spot) != 0) {
                if (CALL(Pick_IsConfirmed) != 0) {
                    CALL(Place_Tribute, player, spot);
                    return 1;
                }
            }
        }
        return 0;
    }

    return 0;
}
