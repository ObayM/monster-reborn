#include "../types/summon.h"

/* Gilasaurus: asks to special summon itself from the graveyard */
GAME_FN(0x590870, CDECLCALL, uint16_t, Run_Gilasaurus, (Effect *effect))
{
    if (FIELD(uint8_t, effect, 4) & 4)
        return 0;

    uint8_t step = Ask_RunStep;
    if (step == 0x7e) {
        uint32_t picked = ((uint32_t)Question_Result2 << 16) | (uint32_t)Question_Result;
        uint32_t *picked_slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
        uint32_t player = 1 - (FIELD(uint8_t, effect, 2) & 1);
        *picked_slot = picked;
        uint32_t r = CALL(Summon_SpecialAsk, player, picked_slot, 1, HOW_FROM_GRAVE, 0xe, player);
        return (r & 0xffff0000) | 0x7d;
    }
    if (step == 0x7f) {
        if (Question_Result == 0)
            return 0;
        uint32_t player = 1 - (FIELD(uint8_t, effect, 2) & 1);
        uint32_t r = CALL(Question_SummonFromGrave, player, effect->id, 0);
        return (r & 0xffff0000) | 0x7e;
    }
    if (step == 0x80) {
        uint32_t player = 1 - (FIELD(uint8_t, effect, 2) & 1);
        if (CALL(Selection_Build, player, KIND_GILASAURUS, 0) == 0)
            return 0;
        if (CALL(Field_CountFreeZones, player) == 0)
            return 0;
        if (CALL(Player_CanSpecialSummon, player) == 0)
            return 0;
        uint32_t r = CALL(Question_YesNo, player, KIND_GILASAURUS);
        return (r & 0xffff0000) | 0x7f;
    }
    return ((uint32_t)step - 0x80) & 0xffff0000;
}
