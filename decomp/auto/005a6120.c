#include "../decomp.h"

/* scans slots from the current index in the Duel_ListState state word; the first slot passing the checks is processed and 0 is returned, else 1 */
static void AdvanceSlot_5a6120(void) {
    uint32_t g = GAME_VAR(uint32_t, Duel_ListState);
    uint32_t d = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
    GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)d;
}

GAME_FN(0x5a6120, CDECLCALL, uint32_t, Standby_AxeDragonute, (uint32_t param)) {
    while ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00) <= 0x400) {
        uint32_t idx = (GAME_VAR(uint32_t, Duel_ListState) >> 8) & 0x7f;
        uint32_t off = (param & 1) * 0xd44 + idx * 0x90;
        uint32_t val = GAME_VAR(uint32_t, Place_Card + off) & 0xfff;
        if (CALL(Place_HasActive, param, idx, 0x459) != 0) {
            if (CALL(Field_CountMonsters, param) == 1) {
                CALL(Event_ShowEffect, param, val, idx);
                if ((GAME_VAR(uint8_t, Place_Flags + off) & 1) == 0) {
                    CALL(Monster_SwitchPositionBy, param, idx, 0, 0, 0);
                }
                CALL(Place_ChangeFlag, param, idx, 0x11, 1);
                AdvanceSlot_5a6120();
                return 0;
            }
        }
        AdvanceSlot_5a6120();
    }
    return 1;
}
