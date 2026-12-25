#include "../types/events.h"

/* Asks which monster type to declare, then posts the answer as a value. */
GAME_FN(0x595ce0, CDECLCALL, uint32_t, Ask_DeclareType, (Effect *effect))
{
    uint8_t step = Ask_TargetStep;

    if (step == 0) {
        effect->flags &= 0x1fff;
        CALL(Question_MonsterType, effect->player, effect->id);
    } else if (step == 1) {
        uint16_t from = effect->from;
        uint32_t packed = ((uint32_t)(uintptr_t)effect & 0xffff0000u) | from;
        CALL(Event_Post, (packed << 15) | EVENT_SET_VALUE, effect->place, (uint16_t)(Question_Result + 1), 0u);
    } else {
        return 1;
    }

    /* the step counts in one byte, so add 1 without a carry into the byte above it */
    step = Ask_TargetStep;
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)((uint8_t)(step + 1) ^ step);
    return 0;
}
