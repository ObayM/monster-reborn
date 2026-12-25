#include "../decomp.h"

GAME_FN(0x5a4010, CDECLCALL, uint32_t, BattleStep_Close, (uint32_t param_1)) {
    uint32_t p;
    for (p = 0; (int32_t)p < 2; p++) {
        uint32_t slot;
        uint32_t addr = ADDR(SpellPlace_Card) + (p & 1) * 0xd44;
        for (slot = 5; (int32_t)slot < 10; slot++) {
            uint32_t v = GAME_VAR(uint16_t, addr) & 0xfff;
            uint32_t id = CALL(Card_Kind, v);
            if ((uint16_t)id == 0x590) {
                CALL(Field_DropLinksTo, p, slot);
            }
            addr += 0x90;
        }
    }
    CALL(Player_ChangeFlag, param_1, 0x12, 1);
    return 1;
}
