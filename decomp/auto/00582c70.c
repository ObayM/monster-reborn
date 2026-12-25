#include "../types/duel.h"

/* Jam Defender: moves an attack onto a Revival Jam of the defending player */
GAME_FN(0x582c70, CDECLCALL, int32_t, CanUse_JamDefender, (Effect *effect, Effect *cause, int32_t flag)) {
    if (flag != 0) return 0;
    if (cause != NULL && cause->id == effect->id) return 0;
    if ((effect->from & 0xfc0) != 0x480) return 0;

    uint32_t effect_player = effect->from & 1;
    uint32_t attack_player = FIELD(uint8_t, effect, 0x10);
    uint32_t defend_player = FIELD(uint8_t, effect, 0x12);
    uint32_t defend_zone = FIELD(uint8_t, effect, 0x13);
    if (attack_player != 1 - effect_player) return 0;
    if (defend_player != effect_player) return 0;
    if (defend_zone > 4) return 0;

    if (PLACE_OF(defend_player, defend_zone)->card.id == 0) return 0;
    return (int32_t)CALL(Field_CountActiveExcept, defend_player, KIND_REVIVAL_JAM, defend_zone) > 0;
}
