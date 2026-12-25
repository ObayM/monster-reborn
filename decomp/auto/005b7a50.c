#include "../decomp.h"

GAME_FN(0x5b7a50, CDECLCALL, uint32_t, Cpu_StepBattle, (void)) {
    uint8_t state = Cpu_SubStep;

    if (state == 0) {
        uint32_t sel = Duel_Phase & 1;
        GAME_VAR(uint16_t, ADDR(Player_Attacked) + sel * 0xd44) = 0;
        if (CALL(Player_CanBattle, Duel_Phase & 1) == 0)
            return 1;
        if (CALL(Cpu_PickAttacker, Duel_Phase & 1) == 0)
            return 1;
        if (CALL(Cpu_PlayLimiterRemoval, Duel_Phase & 1) != 0)
            return 0;
        GAME_VAR(uint16_t, ADDR(Duel_Phase)) &= 0xff;
        Duel_PhaseStep &= 0xff00;
    } else if (state == 1) {
        if (CALL(Battle_Run, Duel_Phase & 1) == 0)
            return 0;
    } else if (state == 2) {
        uint16_t w = GAME_VAR(uint16_t, ADDR(Duel_Phase));
        uint16_t ax = (uint16_t)(w << 15);
        ax |= 0x54;
        CALL(Event_Post, (uint32_t)ax, 0, 0, 0);
        return 1;
    } else {
        return 0;
    }

    {
        uint32_t al = Cpu_SubStep;
        uint32_t dx = ((al + 1) ^ al) & 0xff;
        GAME_VAR(uint16_t, ADDR(Cpu_SubStep)) ^= (uint16_t)dx;
    }
    return 0;
}
