#include "../cards.h"

/* Graceful Dice and Skull Dice: roll a die and change every monster of one player */
GAME_FN(0x58ca70, CDECLCALL, uint32_t, Run_RollDice, (Effect *effect))
{
    uint32_t roll = (uint32_t)CALL(Rand_Range, 6) + 1;
    if (effect->negated) return roll & 0xffff0000u;

    uint32_t kind = KIND((roll & 0xffff0000u) | effect->id);
    uint32_t target, number, extra;
    if (kind == KIND_GRACEFUL_DICE) {
        target = effect->player;
        number = 0xe2;
        extra = 0;
    } else if (kind == KIND_SKULL_DICE) {
        target = 1 - effect->player;
        number = 0xe3;
        extra = 0;
    } else {
        target = (uint32_t)(uintptr_t)effect;
        number = target;
        extra = kind - KIND_SKULL_DICE;
    }

    CALL(Event_Post, ((extra & 0xffff0000u) | effect->from) << 15 | number, roll, effect->place, 0);

    uint32_t result = target & 1;
    for (uint32_t place = 0; place < 5; place++) {
        Place *there = PLACE_OF(target, place);
        if (!there->face_up || !there->card.id) continue;
        result = CALL(Place_AddLinkFrom, effect->player, effect->id, (place & 0xff) << 8 | (target & 0xff),
                      (roll & 0xff) << 8 | LINK_STATS_MARK);
    }
    return result & 0xffff0000u;
}
