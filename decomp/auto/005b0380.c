#include "../decomp.h"

GAME_FN(0x5b0380, CDECLCALL, uint32_t, Cpu_HasRoomForSpell, (uint32_t p, uint32_t id)) {
    uint32_t side = p & 1;
    if ((uint16_t)CALL(Card_SpellIcon, id) == 2) {
        uint32_t v = GAME_VAR(uint32_t, ADDR(FieldPlace_Card) + side * 3396) & 0xfff;
        return (uint16_t)v != (uint16_t)id;
    }
    {
        int32_t empty = 0;
        int32_t i;
        uint32_t addr = ADDR(SpellPlace_Card) + side * 3396;
        for (i = 5; i < 10; i++) {
            uint32_t v = GAME_VAR(uint32_t, addr) & 0xfff;
            if (v == (id & 0xffff)) {
                return 0;
            }
            if (v == 0) {
                empty++;
            }
            addr += 0x90;
        }
        return empty > 1;
    }
}
