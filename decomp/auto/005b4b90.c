#include "../types/duel.h"

typedef struct MonsterStats {
    int32_t unknown0;
    int32_t attack;
    int32_t defense;
} MonsterStats;

static Place *PlaceAt(uint32_t player, uint32_t offset) {
    return (Place *)(ADDR(Place_Card) + player * sizeof(Player) + offset);
}

/* wants it when a face up monster of the other player is on the higher side of our best attack in its position
 * and on the lower side of it in the other one */
GAME_FN(0x5b4b90, CDECLCALL, int32_t, Cpu_WantsWindstormOfEtaqua, (Effect *effect)) {
    int32_t best_attack = (int32_t)effect;
    int32_t best_defense;
    MonsterStats stats;

    CALL(Field_GetBestStats, FIELD(uint8_t, effect, 2) & 1, &best_attack, &best_defense, 1);

    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    for (uint32_t place = 0, offset = 0; offset <= 4 * sizeof(Place); place++, offset += sizeof(Place)) {
        Place *spot = PlaceAt(player ^ 1, offset);
        if (spot->card.id == 0 || !spot->face_up)
            continue;

        CALL(Monster_CalcStats, 1 - player, place, &stats);
        player = FIELD(uint8_t, effect, 2) & 1;
        if (PlaceAt(player ^ 1, offset)->defense) {
            if (stats.defense > best_attack && stats.attack < best_attack)
                return 1;
        } else if (stats.attack > best_attack && stats.defense < best_attack) {
            return 1;
        }
    }
    return 0;
}
