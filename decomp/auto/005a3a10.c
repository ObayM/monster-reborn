#include "../decomp.h"

GAME_FN(0x5a3a10, CDECLCALL, uint32_t, BattleStep_Next, (uint32_t param_1)) {
    uint32_t dat = GAME_VAR(uint32_t, Battle_State);
    uint32_t uVar3 = ((dat & 0xffffu) >> 1) & 1u;
    uint32_t uVar2 = ((dat & 0xffffu) >> 0xb) & 7u;

    if (CALL(Place_HasMark, uVar3, uVar2, 0x4b1) != 0) {
        uVar2 = (GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7u;
        CALL(Place_PostMarkDrop, uVar3, uVar2, 0x4b1, 0);
        uVar2 = (GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7u;
        if ((*(uint8_t *)(uintptr_t)(Place_Flags + uVar2 * 0x90u + uVar3 * 0xd44u) & 1u) != 0) {
            uint16_t w = *(uint16_t *)(uintptr_t)(0xa57856u - (param_1 << 4));
            CALL(Event_ShowEffect, uVar3, (uint32_t)w, uVar2);
            uVar2 = (GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7u;
            CALL(Monster_SwitchPositionBy, uVar3, uVar2, 0, 0, 0);
        }
    }
    CALL(Duel_ChangeFlag, 0, 0);
    {
        uint8_t b = GAME_VAR(uint8_t, Duel_Phase);
        GAME_VAR(uint16_t, Duel_PhaseStep) &= 0xff00u;
        GAME_VAR(uint16_t, Duel_Phase) = (uint16_t)(b | 0x100u);
    }
    return 0;
}
