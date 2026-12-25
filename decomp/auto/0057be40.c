#include "../types/chain.h"

/* Shadow of Eyes targets a face-down defense monster of the other player that was just set or summoned */
GAME_FN(0x57be40, CDECLCALL, uint32_t, Target_ShadowOfEyes, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);
    int32_t count;
    int32_t i;

    if (spot->card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if ((int32_t)place >= 5) {
        return 0;
    }
    if (spot->face_up) {
        return 0;
    }
    if (!spot->defense) {
        return 0;
    }
    if (CALL(Place_CanBeTargeted, player, place) == 0) {
        return 0;
    }

    count = CHAIN_STATE.trigger_count;
    if (count <= 0) {
        return 0;
    }

    for (i = 0; i < count; i++) {
        uint8_t kind = CHAIN_STATE.trigger_kinds[i];
        uint16_t about;

        if (kind != TRIGGER_SPECIAL_SUMMON && kind != TRIGGER_SET_OR_TURNED) {
            continue;
        }
        about = (uint16_t)CHAIN_STATE.trigger_places[i];
        if (player != (about >> 8 & 1)) {
            continue;
        }
        if (place != (about >> 9 & 0xf)) {
            continue;
        }
        if (about & 0x4000) {
            continue;
        }
        if (about & 0x2000) {
            return 1;
        }
    }
    return 0;
}
