#include "../types/events.h"

/* Carries one step of the hand exchange questions on and moves to the next card's step. */
GAME_FN(0x58cb70, CDECLCALL, uint32_t, Run_Exchange, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000u;

    switch (Ask_RunStep) {
    case KIND_ANSATSU: {
        uint16_t picked = Question_Result;
        effect->targets[1] = picked;
        uint32_t r = CALL(Event_Post, EVENT_OF(effect->player, EVENT_SWAP_HAND_CARDS), picked, effect->targets[0], 0);
        return (r & 0xffff0000u) | 0x64;
    }
    case KIND_KING_OF_THE_BEASTS: {
        uint16_t picked = Question_Result;
        effect->targets[0] = picked;
        uint32_t r = CALL(Question_OpponentsHandCard, 1 - effect->player);
        return (r & 0xffff0000u) | KIND_ANSATSU;
    }
    case KIND_ASSAULT_MERCENARY: {
        uint32_t r = CALL(Question_OpponentsHandCard, effect->player);
        return (r & 0xffff0000u) | KIND_KING_OF_THE_BEASTS;
    }
    }

    return (uint32_t)effect & 0xffff0000u;
}
