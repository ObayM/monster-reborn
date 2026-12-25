#include "../types/chain.h"

/* Time Machine: needs exactly one monster just destroyed in battle that can be brought back */
GAME_FN(0x5801c0, CDECLCALL, uint32_t, CanUse_TimeMachine, (Effect *effect, uint32_t cause, uint32_t flag)) {
    (void)cause;
    if (flag != 0)
        return 0;
    uint16_t from = effect->from;
    if ((from & 0xfc0) != 0x540)
        return 0;
    if (!CALL(Player_CanSpecialSummon, (uint32_t)(from & 1)))
        return 0;

    uint32_t state = Trigger_State;
    int32_t count = (int32_t)((state >> 8) & 0x7f);
    int32_t found_count = 0;
    if (count <= 0)
        return 0;
    for (int32_t i = 0; i < count; ++i) {
        if ((&Trigger_Kinds)[i] != TRIGGER_DESTROYED_IN_BATTLE)
            continue;
        uint32_t destroyed = (&Trigger_Places)[i];
        if ((destroyed & 0x8000) != 0 && (destroyed & 0x4000) != 0 && (destroyed & 0x3c0000) == 0x380000)
            ++found_count;
    }
    if (found_count != 1)
        return 0;

    uint32_t value = (uint32_t)FIELD(uint16_t, effect, 0x10) | ((uint32_t)FIELD(uint16_t, effect, 0x12) << 16);
    if ((value & 0x8000) == 0 || (value & 0x4000) == 0 || (value & 0x3c0000) != 0x380000)
        return 0;

    uint32_t location = CALL(Card_FindLocation, value & 0xff);
    if ((int32_t)CALL(Field_FindFreeZone, (value >> 8) & 1) < 0)
        return 0;
    if (((location >> 8) & 0xff) != PLACE_GRAVE)
        return 0;

    uint16_t *card = (uint16_t *)CALL(Card_At, location & 0xff, PLACE_GRAVE, location >> 16);
    if (!CALL(Card_IsMonster, (uint32_t)(*card & 0xfff)))
        return 0;
    if (!CALL(Card_CanBeRevived, card))
        return 0;
    if (CALL(Card_IsToon, (uint32_t)(*card & 0xfff)) && !CALL(Player_HasToonWorld, (uint32_t)(effect->player)))
        return 0;
    return 1;
}
