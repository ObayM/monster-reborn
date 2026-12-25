#include "../types/chain.h"

/* Chain Destruction can hit a face up monster that was just summoned and has at most 2000 attack */
GAME_FN(0x57b010, CDECLCALL, uint32_t, Target_ChainDestruction, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (PLACE_OF(player, place)->card.id == 0) return 0;
    if (place >= 5) return 0;
    if (!PLACE_OF(player, place)->face_up) return 0;

    if (!CALL(Place_CanBeTargeted, player, place)) return 0;
    if ((int32_t)CALL(Monster_Attack, player, place) > 2000) return 0;

    int count = CHAIN_STATE.trigger_count;
    if (count <= 0) return 0;

    for (int i = 0; i < count; i++) {
        uint8_t kind = CHAIN_STATE.trigger_kinds[i];
        if (kind >= TRIGGER_NORMAL_SUMMON && kind <= TRIGGER_SPECIAL_SUMMON) {
            uint32_t summoned = CHAIN_STATE.trigger_places[i];
            if (player == (summoned >> 8 & 1) && place == (summoned >> 9 & 0xf)) return 1;
        }
    }
    return 0;
}
