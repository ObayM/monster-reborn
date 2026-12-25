#include "../types/cursor.h"
#include "../types/events.h"

/* the question's step is bits 9 to 15 of Question_State */
static uint16_t one_step_on(uint32_t state)
{
    return (uint16_t)(((state & 0xfe00) + 0x200) ^ (state & 0x1ff));
}

static uint16_t one_step_back(uint32_t state)
{
    return (uint16_t)((~state & 0x1ff) ^ ((state & 0xfe00) - 1));
}

/* The Forceful Sentry, Dust Tornado and Major Riot: a card is picked from the player's hand */
GAME_FN(0x5a9d20, CDECLCALL, uint32_t, Ask_HandCard, (uint32_t player, uint32_t card)) {
    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State));
    switch ((uint16_t)state >> 9) {
    case 0:
        if (!IS_COMPUTER(player)) {
            uint16_t kind = CALL(Card_Kind, card);
            if (kind == KIND_THE_FORCEFUL_SENTRY) {
                CALL(Dialog_SetText, 0x1f);
            } else if (kind == KIND_DUST_TORNADO) {
                CALL(Dialog_SetText, 0x2e);
            }
            state = GAME_VAR(uint32_t, ADDR(Question_State));
        }
        Question_Result = 0;
        Question_State = one_step_on((uint16_t)state);
        return 0;
    case 1: {
        uint16_t index;
        if (IS_COMPUTER(player)) {
            index = (uint16_t)CALL(Rand_Range, PLAYER_OF(player)->hand_count);
        } else {
            CALL(Hint_WrongTarget);
            if (Input_Pressed & INPUT_CANCEL) {
                Question_State = one_step_back(GAME_VAR(uint32_t, ADDR(Question_State)));
                return 0;
            }
            if (CALL(Pick_ClickedOn, PICK_HAND) == 0) return 0;
            index = (uint16_t)Cursor_Index;
        }
        Question_Result = index;

        uint32_t picked = PLAYER_OF(player)->hand[index].id;
        switch ((uint16_t)CALL(Card_Kind, card)) {
        case KIND_THE_FORCEFUL_SENTRY:
            break;
        case KIND_DUST_TORNADO:
            if (CALL(Card_IsMonster, picked) != 0) return 0;
            if (CALL(Card_IsUnplayable, picked) != 0) return 0;
            break;
        case KIND_MAJOR_RIOT:
            if (CALL(Card_IsMonster, picked) == 0) return 0;
            if ((uint16_t)CALL(Card_Level, picked) >= 5) return 0;
            if (CALL(Card_IsSpecialSummonOnly, picked) != 0) return 0;
            break;
        default:
            return 0;
        }
        if (!IS_COMPUTER(player) && CALL(Pick_IsConfirmed) == 0) return 0;

        CALL(Event_Post, EVENT_OF(player, EVENT_LOOK_AT_CARD), player,
             (uint8_t)Question_Result << 8 | PLACE_HAND, 0);
        return 1;
    }
    }
    return 1;
}
