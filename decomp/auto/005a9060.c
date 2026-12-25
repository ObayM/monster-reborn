#include "../types/duel.h"

/* one step of the discard question: lets a card be picked and counts down when one was taken */
GAME_FN(0x5a9060, CDECLCALL, uint32_t, Discard_Step, (void)) {
    if ((Command_State & 0x4000) == 0 && Event_Count == 0) {
        uint32_t player = SEATS.viewer;
        if (PLAYER_OF(player)->hand_count == 0)
            return 1;
        if ((Discard_Left & 0xff) == 0)
            return 1;
        if (CALL(Discard_PickCard, Question_Arg2) != 0) {
            uint32_t left = Discard_Left;
            Discard_Left = (left & 0xffffff00) | ((left - 1) & 0xff);
        }
    }
    return 0;
}
