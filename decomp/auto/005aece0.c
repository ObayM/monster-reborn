#include "../decomp.h"

/* only one weaker than the card it's for */
GAME_FN(0x5aece0, CDECLCALL, uint32_t, Cpu_PickTributeFor, (uint32_t player, uint32_t skip, uint32_t kind, int32_t for_summon)) {
    uint32_t pick_for_summon = (for_summon == 0) ? 1u : 0u;
    uint32_t spot = CALL(Cpu_PickCheapTribute, player, skip, pick_for_summon);
    if (spot != 0xffffffff) {
        return spot;
    }

    spot = CALL(Cpu_PickTribute, player, skip, pick_for_summon);
    if (spot != 0xffffffff) {
        uint32_t victim_player = spot & 0xff;
        uint32_t victim_place = (spot >> 8) & 0xff;
        int32_t victim_attack = (int32_t)CALL(Monster_Attack, victim_player, victim_place);
        int32_t needed = (int32_t)(CALL(Card_Attack, kind) & 0xffff);
        if (needed > victim_attack) {
            return spot;
        }
    }
    return 0xffffffff;
}
