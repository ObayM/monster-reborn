#include "../types/duel.h"

/* The three trap holes: a face-up monster of the other player, kept down by its stats */
GAME_FN(0x5804f0, CDECLCALL, uint32_t, CanUse_TrapHole, (Effect *effect)) {
    /* the low word of value: the monster the trap falls on */
    uint16_t target = FIELD(uint16_t, effect, 0x10);

    if (effect->index != 5 && effect->index != 6)
        return 0;

    uint32_t place = target >> 9 & 0xf;
    uint32_t player = target >> 8 & 1;
    Place *spot = PLACE_OF(player, place);

    if (spot->card.id == 0)
        return 0;
    if (!spot->face_up)
        return 0;
    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;
    if (player == effect->player)
        return 0;

    switch (CALL(Card_Kind, effect->id) & 0xffff) {
    case KIND_HOUSE_OF_ADHESIVE_TAPE:
        return (int32_t)CALL(Monster_Defense, player, place) <= 500;
    case KIND_EATGABOON:
        return (int32_t)CALL(Monster_Attack, player, place) <= 500;
    case KIND_TRAP_HOLE:
        return (int32_t)CALL(Monster_Attack, player, place) >= 1000;
    }
    return 0;
}
