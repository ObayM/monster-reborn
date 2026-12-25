#include "../types/duel.h"

/* the strongest face-up monster the equip card may be put on */
GAME_FN(0x5b0150, CDECLCALL, int32_t, Cpu_PickEquipTarget, (Effect *effect, uint32_t player, int32_t skip_place, int32_t fallback)) {
    uint8_t *cards = (uint8_t *)ADDR(Place_Card);
    int32_t best_score = -1;
    int32_t best_place = -1;
    int32_t place;
    uint32_t offset;

    for (place = 0, offset = 0; offset < 5 * sizeof(Place); offset += sizeof(Place), place++) {
        Place *spot;
        int32_t score;
        uint32_t kind;

        if (place == skip_place) continue;
        spot = (Place *)(cards + offset + (player & 1) * sizeof(Player));
        if (spot->card.id == 0) continue;
        if (!spot->face_up) continue;
        if (CALL(Target_Equip, effect, ((place & 0xff) << 8) | (player & 0xff)) == 0) continue;
        score = (int32_t)CALL(Monster_Attack, player, place);
        if (CALL(Place_HasMark, player, place, KIND_CHANGE_OF_HEART) != 0) continue;
        if (CALL(Monster_MayAttack, player, place, 1) == 0) continue;
        kind = CALL(Card_Kind, spot->card.id) & 0xffff;
        if ((int32_t)kind > KIND_MAHA_VAILO) {
            if (kind == KIND_GEARFRIED_THE_IRON_KNIGHT) score = -1;    /* it destroys the card given to it */
        } else if (kind == KIND_MAHA_VAILO) {
            score += 500;
        } else if (kind == KIND_RED_EYES_B_DRAGON || kind == KIND_ZOA) {
            /* Metalmorph on one of them is worth taking at once */
            if ((CALL(Card_Kind, effect->id) & 0xffff) == KIND_METALMORPH) return place;
        }
        if (best_score < score) {
            best_score = score;
            best_place = place;
        }
    }

    if (fallback != 0 && best_place == -1) {
        for (place = 0, offset = 0; offset < 5 * sizeof(Place); offset += sizeof(Place), place++) {
            Place *spot;

            if (place == skip_place) continue;
            spot = (Place *)(cards + offset + (player & 1) * sizeof(Player));
            if (spot->card.id == 0 || !spot->face_up) continue;
            if (CALL(Target_Equip, effect, ((place & 0xff) << 8) | (player & 0xff)) != 0) return place;
        }
    }
    return best_place;
}
