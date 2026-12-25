#include "../types/net.h"

/* passes the question that just opened on to the other player's computer and waits for its answer */
GAME_FN(0x5bccc0, CDECLCALL, void, Question_Start, (void))
{
    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State)) & 0x1fc;
    uint8_t seats = Duel_Seats;
    uint8_t open_state = (uint8_t)state | 2;
    uint16_t message[9];

    Question_State = (uint16_t)((state & 0xffff) | 2);
    /* the question is for the player who is not on this screen */
    if ((((uint32_t)(uint8_t)~seats & 1) ^ (((uint32_t)open_state >> 2) & 1)) & 0xffff)
        return;
    if ((Duel_Phase & 0x10) == 0)
        return;
    state = GAME_VAR(uint32_t, ADDR(Question_State));
    if ((state & 0x1f8) == 0x18)    /* QUESTION_DISCARD_RANDOM: there is nothing to answer */
        return;
    message[0] = (uint16_t)((state >> 3) & 0x3f);
    CALL(MemCopy, (uint8_t *)message + 2, ADDR(Question_Arg), 16);    /* Question_Arg: Question_Arg */
    CALL(Net_Send, NET_QUESTION, (uint32_t)(uintptr_t)message, sizeof(message));
    uint32_t pending = Pending_Questions;
    pending &= ~0x4000u;
    GAME_VAR(uint8_t, ADDR(Question_State)) |= 1;
    Pending_Questions = pending;
}
