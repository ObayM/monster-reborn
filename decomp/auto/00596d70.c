#include "../decomp.h"

/* dispatches on a global state byte and advances a small state machine */
GAME_FN(0x596d70, CDECLCALL, uint32_t, sub_596d70, (uint8_t *param_1)) {
    uint8_t buf[256];
    uint32_t state = GAME_VAR(uint8_t, Ask_TargetStep);

    switch (state) {
    case 0: {
        FIELD(uint16_t, param_1, 4) &= 0x1fff;
        uint32_t sel = FIELD(uint8_t, param_1, 2) & 1u;
        uint32_t flags = GAME_VAR(uint32_t, Duel_Seats);
        if (((((flags >> 1) & 3u) >> sel) & 1u) == 0u) {
            CALL(Format_PercentD, (uint32_t)buf, 0x9Bu, 2u);
            CALL(Dialog_SetText, (uint32_t)buf);
            uint8_t cur = GAME_VAR(uint8_t, Ask_TargetStep);
            GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(cur + 1u);
            return 0;
        }

        int32_t found = 0;
        int32_t outer = 0;
        do {
            int32_t inner = 0;
            uint32_t b = (FIELD(uint8_t, param_1, 2) & 1u) ^ (outer == 0 ? 1u : 0u);
            do {
                uint32_t r = CALL(Zone_IsFree, b, (uint32_t)inner);
                if (r != 0u) {
                    uint32_t low = (((uint32_t)FIELD(uint16_t, param_1, 2) << 15) & 0xffffu) | 8u;
                    uint32_t third = ((uint32_t)(uint8_t)inner) << 8;
                    CALL(Event_Post, (r & 0xffff0000u) | low, b, third, 1u);
                    CALL(sub_592a50, (uint32_t)param_1, third | b);
                    found = found + 1;
                    if (found > 1) {
                        return 1;
                    }
                }
                inner = inner + 1;
            } while (inner < 5);
            outer = outer + 1;
        } while (outer < 2);
        return 1;
    }

    case 1: {
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0u) {
            uint8_t cur = GAME_VAR(uint8_t, Ask_TargetStep);
            GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(cur - 1u);
            return 0;
        }

        CALL(Hint_WrongTarget);
        uint32_t side = GAME_VAR(uint32_t, Cursor_Player);
        uint32_t sum = GAME_VAR(uint32_t, Cursor_Place) + GAME_VAR(uint32_t, Cursor_Index);
        int32_t idx = (int32_t)sum;
        if (4 < idx) {
            return 0;
        }
        uint32_t r = CALL(Zone_IsFree, GAME_VAR(uint32_t, Cursor_Player), (uint32_t)idx);
        if (r == 0u) {
            return 0;
        }

        CALL(sub_449780, side, (uint32_t)idx);
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x201u) == 0u) {
            return 0;
        }

        uint32_t low = (((uint32_t)FIELD(uint16_t, param_1, 2) << 15) & 0xffffu) | 8u;
        uint32_t first = (GAME_VAR(uint32_t, Input_Pressed) & 0xffff0000u) | low;
        uint32_t third = ((uint32_t)(uint8_t)idx) << 8;
        CALL(Event_Post, first, side, third, 1u);
        uint32_t packed = third | (side & 0xffu);
        CALL(sub_592a50, (uint32_t)param_1, packed);

        uint8_t cur = GAME_VAR(uint8_t, Ask_TargetStep);
        GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(cur + 1u);
        return 0;
    }

    case 2: {
        uint8_t cur = GAME_VAR(uint8_t, Ask_TargetStep);
        GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(cur + 1u);
        return 0;
    }

    case 3: {
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0u) {
            return 0;
        }

        CALL(Hint_WrongTarget);
        uint32_t side = GAME_VAR(uint32_t, Cursor_Player);
        uint32_t sum = GAME_VAR(uint32_t, Cursor_Place) + GAME_VAR(uint32_t, Cursor_Index);
        int32_t idx = (int32_t)sum;
        if (4 < idx) {
            return 0;
        }
        uint32_t r = CALL(Zone_IsFree, GAME_VAR(uint32_t, Cursor_Player), (uint32_t)idx);
        if (r == 0u) {
            return 0;
        }

        uint32_t third = ((uint32_t)(uint8_t)idx) << 8;
        uint32_t packed = third | (side & 0xffu);
        if ((uint16_t)packed == FIELD(uint16_t, param_1, 6)) {
            return 0;
        }

        CALL(sub_449780, side, (uint32_t)idx);
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x201u) == 0u) {
            return 0;
        }

        uint32_t low = (((uint32_t)FIELD(uint16_t, param_1, 2) << 15) & 0xffffu) | 8u;
        CALL(Event_Post, low, side, third, 1u);
        CALL(sub_592a50, (uint32_t)param_1, packed);

        uint8_t cur = GAME_VAR(uint8_t, Ask_TargetStep);
        GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(cur + 1u);
        return 0;
    }

    default:
        return 1;
    }
}
