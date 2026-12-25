#include "../types/duel.h"

/* Ground Collapse: two monster zones are shut, picked by the player or searched out for the computer. */
GAME_FN(0x596d70, CDECLCALL, uint32_t, Ask_GroundCollapse, (Effect *effect)) {
    uint8_t text[256];
    uint32_t step = Ask_TargetStep;

    switch (step) {
    case 0: {
        FIELD(uint16_t, effect, 4) &= 0x1fff;
        uint32_t player = FIELD(uint8_t, effect, 2) & 1u;
        uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        if (((((seats >> 1) & 3u) >> player) & 1u) == 0u) {
            CALL(Format_PercentD, text, 0x9Bu, 2u);
            CALL(Dialog_SetText, text);
            uint8_t next = Ask_TargetStep;
            Ask_TargetStep = (uint8_t)(next + 1u);
            return 0;
        }

        int32_t found = 0;
        int32_t round = 0;
        do {
            int32_t zone = 0;
            uint32_t side = (FIELD(uint8_t, effect, 2) & 1u) ^ (round == 0 ? 1u : 0u);
            do {
                uint32_t spot = CALL(Zone_IsFree, side, (uint32_t)zone);
                if (spot != 0u) {
                    uint32_t number = (((uint32_t)FIELD(uint16_t, effect, 2) << 15) & 0xffffu) | 8u;
                    uint32_t shifted = ((uint32_t)(uint8_t)zone) << 8;
                    CALL(Event_Post, (spot & 0xffff0000u) | number, side, shifted, 1u);
                    CALL(Effect_PushTarget, effect, shifted | side);
                    found = found + 1;
                    if (found > 1) {
                        return 1;
                    }
                }
                zone = zone + 1;
            } while (zone < 5);
            round = round + 1;
        } while (round < 2);
        return 1;
    }

    case 1: {
        if ((Input_Pressed & 0x102u) != 0u) {
            uint8_t next = Ask_TargetStep;
            Ask_TargetStep = (uint8_t)(next - 1u);
            return 0;
        }

        CALL(Hint_WrongTarget);
        uint32_t side = Cursor_Player;
        uint32_t picked = Cursor_Place + Cursor_Index;
        int32_t zone = (int32_t)picked;
        if (4 < zone) {
            return 0;
        }
        uint32_t spot = CALL(Zone_IsFree, side, (uint32_t)zone);
        if (spot == 0u) {
            return 0;
        }

        CALL(FieldView_MarkZone, side, (uint32_t)zone);
        if ((Input_Pressed & 0x201u) == 0u) {
            return 0;
        }

        uint32_t number = (((uint32_t)FIELD(uint16_t, effect, 2) << 15) & 0xffffu) | 8u;
        uint32_t first = (Input_Pressed & 0xffff0000u) | number;
        uint32_t shifted = ((uint32_t)(uint8_t)zone) << 8;
        CALL(Event_Post, first, side, shifted, 1u);
        uint32_t target = shifted | (side & 0xffu);
        CALL(Effect_PushTarget, effect, target);

        uint8_t next = Ask_TargetStep;
        Ask_TargetStep = (uint8_t)(next + 1u);
        return 0;
    }

    case 2: {
        uint8_t next = Ask_TargetStep;
        Ask_TargetStep = (uint8_t)(next + 1u);
        return 0;
    }

    case 3: {
        if ((Input_Pressed & 0x102u) != 0u) {
            return 0;
        }

        CALL(Hint_WrongTarget);
        uint32_t side = Cursor_Player;
        uint32_t picked = Cursor_Place + Cursor_Index;
        int32_t zone = (int32_t)picked;
        if (4 < zone) {
            return 0;
        }
        uint32_t spot = CALL(Zone_IsFree, side, (uint32_t)zone);
        if (spot == 0u) {
            return 0;
        }

        uint32_t shifted = ((uint32_t)(uint8_t)zone) << 8;
        uint32_t target = shifted | (side & 0xffu);
        if ((uint16_t)target == FIELD(uint16_t, effect, 6)) {
            return 0;
        }

        CALL(FieldView_MarkZone, side, (uint32_t)zone);
        if ((Input_Pressed & 0x201u) == 0u) {
            return 0;
        }

        uint32_t number = (((uint32_t)FIELD(uint16_t, effect, 2) << 15) & 0xffffu) | 8u;
        CALL(Event_Post, number, side, shifted, 1u);
        CALL(Effect_PushTarget, effect, target);

        uint8_t next = Ask_TargetStep;
        Ask_TargetStep = (uint8_t)(next + 1u);
        return 0;
    }

    default:
        return 1;
    }
}
