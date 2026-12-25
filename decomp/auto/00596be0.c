#include "../types/duel.h"

static uint32_t InsectImitation_Finish(Effect *effect, uint32_t player, uint32_t place)
{
    uint32_t offset = place * 0x90u + (player & 1u) * 0xd44u;
    uint16_t *base = &GAME_VAR(uint16_t, ADDR(Place_Card));
    uint16_t raw = *(uint16_t *)((uint8_t *)base + offset);
    uint32_t value = ((uint32_t)raw) & 0xfffu;
    uint32_t result = CALL(Card_Level, value);
    result = result + 1u;
    CALL(Effect_PushTarget, effect, result);
    return 1;
}

GAME_FN(0x596be0, CDECLCALL, uint32_t, Ask_InsectImitation, (Effect *effect))
{
    uint8_t state = Ask_TargetStep;

    if (state == 0) {
        uint32_t bits;
        uint32_t shift;
        uint32_t outer;

        effect->flags &= 0x1fff;

        bits = ((uint32_t)Duel_Seats >> 1) & 3u;
        shift = (uint32_t)(FIELD(uint8_t, effect, 2) & 1u);

        if (((bits >> shift) & 1u) != 0) {
            for (outer = 0; outer < 2u; ++outer) {
                uint32_t player = ((uint32_t)(FIELD(uint8_t, effect, 2) & 1u)) ^ ((outer == 0u) ? 1u : 0u);
                uint32_t place;

                for (place = 0; place < 5u; ++place) {
                    if (CALL(Effect_IsTarget, effect, player, place) != 0) {
                        CALL(Place_Tribute, player, place);
                        return InsectImitation_Finish(effect, player, place);
                    }
                }
            }
            return 1;
        }

        CALL(Dialog_SetText, 0x9au);

        {
            uint8_t al = Ask_TargetStep;
            uint8_t dl = (uint8_t)(al + 1u);
            dl = (uint8_t)(dl ^ al);
            GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)dl;
        }
        return 0;
    }

    if (state == 1) {
        if ((Input_Pressed & 0x102u) != 0) {
            uint8_t dl = (uint8_t)(state - 1u);
            dl = (uint8_t)(dl ^ state);
            GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)dl;
            return 0;
        }

        CALL(Hint_WrongTarget);

        if (CALL(Pick_ClickedOn, 0x00f000f0u) == 0) {
            return 0;
        }

        {
            uint32_t cursor_place = Cursor_Place;
            uint32_t cursor_index = Cursor_Index;
            uint32_t cursor_player = Cursor_Player;
            uint32_t place = cursor_place + cursor_index;

            if (CALL(Effect_IsTarget, effect, cursor_player, place) == 0) {
                return 0;
            }
            if (CALL(Pick_IsConfirmed) == 0) {
                return 0;
            }

            CALL(Place_Tribute, cursor_player, place);
            return InsectImitation_Finish(effect, cursor_player, place);
        }
    }

    return 0;
}
