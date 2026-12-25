#include "../types/duel.h"

/* picks a monster to offer as tribute: Cpu_PickCheapTribute first, otherwise the cheapest monster
 * that can be tributed, never the one at skip_spot */
GAME_FN(0x5aed60, CDECLCALL, uint32_t, Cpu_PickTribute, (uint32_t player, uint32_t skip_spot, uint32_t mode))
{
    uint32_t best = 0xffffffffu;
    uint32_t pick = CALL(Cpu_PickCheapTribute, player, skip_spot, mode);
    if (pick == 0xffffffffu) {
        for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
            uint32_t id = PLACE_OF(player, place)->card.id;
            uint32_t spot = (place << 8) | (player & 0xff);
            if (id != 0 && spot != skip_spot && CALL(Cpu_CanTribute, player, player, place, mode) != 0) {
                uint32_t stats[3];
                CALL(Monster_CalcStats, player, place, stats);
                uint32_t cost = stats[2] + stats[1] * 2;
                uint16_t kind = (uint16_t)CALL(Card_Kind, id);
                if (kind == KIND_RELINQUISHED || kind == KIND_THOUSAND_EYES_RESTRICT) cost = 0xfffffffeu;
                if (cost < best) {
                    best = cost;
                    pick = spot;
                }
            }
        }
    }
    return pick;
}
