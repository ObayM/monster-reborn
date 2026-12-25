#include "../decomp.h"

GAME_FN(0x56bf20, CDECLCALL, uint32_t, Monster_CanHitPlayer, (uint32_t p1, int32_t p2)) {
    uint32_t side = (~p1) & 1;
    uint32_t base = ADDR(Place_Card) + side * 0xd44;
    int32_t i;
    for (i = 0; i < 5; i++) {
        uint32_t id = GAME_VAR(uint32_t, base) & 0xfff;
        if (id != 0) {
            uint32_t r = CALL(Card_Kind, id);
            if ((r & 0xffff) != 0x52e) return 0;
            if (CALL(Terrain_Is, 0x14d) == 0) return 0;
            if ((GAME_VAR(uint8_t, base + 6) & 2) == 0) return 0;
        }
        base += 0x90;
    }
    {
        uint32_t addr = ADDR(Place_Card) + (uint32_t)p2 * 0x90 + (p1 & 1) * 0xd44;
        uint32_t v = GAME_VAR(uint16_t, addr) & 0xfff;
        uint32_t r = CALL(Card_Kind, v);
        return (r & 0xffff) != 0x5f3;
    }
}
