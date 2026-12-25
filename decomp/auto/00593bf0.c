#include "../types/cursor.h"

/* Mooyan Curry: the computer recovers its own life points, the player on the screen is asked whose to recover */
GAME_FN(0x593bf0, CDECLCALL, uint32_t, Ask_MooyanCurry, (Effect *effect)) {
    uint8_t seats = Duel_Seats;
    uint32_t computer_players = ((uint32_t)seats >> 1) & 3;
    uint32_t bit_index = effect->player & 1;

    if (computer_players >> bit_index & 1) {
        CALL(Effect_PushTarget, effect, 0);
        return 1;
    }

    uint8_t step = Ask_TargetStep;
    if (step != 0) {
        if (step != 1) return 1;

        /* the answer says which player's life points to recover, seen from the card's owner */
        uint16_t target = (uint16_t)((effect->player & 1) ^ Dialog_Answer);
        CALL(Effect_PushTarget, effect, target);
        Ask_TargetStep = Ask_TargetStep + 1;
        return 0;
    }

    effect->target_count = 0;
    CALL(Dialog_SetText, 0x67);         /* "Whose LP do you wish to recover?" */
    CALL(Dialog_SetKind, DIALOG_TWO_CHOICES, 0);
    Ask_TargetStep = Ask_TargetStep + 1;
    return 0;
}
