#include "../types/events.h"

/* Red-Eyes, Zoa and Level Up! bring their next form out of the deck */
GAME_FN(0x583f40, CDECLCALL, uint32_t, Run_SummonNextForm, (Effect *effect)) {
    uint32_t player = effect->player ^ effect->by_other;
    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
    uint32_t target;

    switch (kind) {
    case KIND_RED_EYES_B_DRAGON: target = KIND_RED_EYES_BLACK_METAL_DRAGON; break;
    case KIND_ZOA: target = KIND_METALZOA; break;
    case KIND_LEVEL_UP: target = KIND_SILENT_MAGICIAN_LV8; break;
    default: target = (uint32_t)effect;
    }

    if (effect->negated)
        return target & 0xffff0000;

    /* the steps of the ask script */
    switch (Ask_RunStep) {
    case 0x7e:
        return CALL(Event_Post, EVENT_OF(player, EVENT_SHUFFLE_DECK), 0, 0, 0) & 0xffff0000;
    case 0x7f:
        CALL(Deck_GetCard, player, CALL(Card_FromKind, target), ADDR(Run_Card));
        return (CALL(Summon_SpecialAsk, player, ADDR(Run_Card), 1, 1, 0xd, player) & 0xffff0000) | 0x7e;
    case 0x80:
        if (CALL(Deck_CountKind, player, target) == 0)
            return 0;
        if (CALL(Player_CanSpecialSummon, player) == 0)
            return 0;
        return CALL(Field_CountFreeZones, player) != 0 ? 0x7f : 0;
    }

    return target & 0xffff0000;
}
