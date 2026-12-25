#include "../types/duel.h"

/* Jam Defender: the attack may be redirected to a face-up Revival Jam */
GAME_FN(0x57c100, CDECLCALL, uint32_t, Target_JamDefender, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if (place >= 5) return 0;
    if (effect->player != player) return 0;

    Place *spot = PLACE_OF(player, place);
    uint32_t revival_jam = CALL(Card_FromKind, KIND_REVIVAL_JAM);
    if (spot->card.id != (revival_jam & 0xffff)) return 0;
    if (CALL(Place_CanBeTargeted, player, place) == 0) return 0;
    if ((uint16_t)target == FIELD(uint16_t, effect, 0x12)) return 0;
    return spot->face_up;
}
