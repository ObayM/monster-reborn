/* The table of effects and the targets they hold */
#include "../../cards.h"

/* Reads one byte of the target list: its low nibble is the player, its high one moves up to the serial bits. */
GAME_FN(0x583440, CDECLCALL, uint32_t, Effect_GetTarget, (const Effect *effect, uint32_t index)) {
    uint8_t packed = (uint8_t)effect->targets[index];
    return ((packed << 4) | packed) & 0xf0f;
}

/* also gives the place of target number index */
GAME_FN(0x583470, CDECLCALL, int32_t, Effect_TargetIsThere, (Effect *effect, int32_t index, uint32_t *out)) {
    uint16_t target = effect->targets[index];
    uint32_t player = TARGET_PLAYER(target);
    uint32_t place = TARGET_PLACE(target);
    uint32_t serial = TARGET_SERIAL(target);

    if (out)
        *out = TABLE_SPOT(player, place);

    if (index >= (int32_t)effect->target_count)
        return 0;

    Card *card = &PLACE_OF(player, place)->card;
    if (card->id == 0)
        return 0;

    return Card_Serial(card->word) == serial;
}

/* Big Shield Gardna, attacked while face down, turns itself over and takes the attack; returns 0 if it did */
GAME_FN(0x583510, CDECLCALL, uint32_t, Effect_GetsPastBigShieldGardna, (Effect *effect, uint32_t player, uint32_t place)) {
    Place *here = PLACE_OF(player, place);
    uint32_t id = here->card.id;

    if (KIND(id) != KIND_BIG_SHIELD_GARDNA) return 1;
    if ((int32_t)place > 4) return 1;
    if (here->face_up) return 1;

    uint32_t serial = Card_Serial(here->card.word);
    if (CALL(Card_IsProhibited, id, serial) != 0) return 1;

    if (!here->defense)
        CALL(Monster_SwitchPositionBy, player, place, 0, 0, id);
    CALL(Place_TurnOverBy, effect, player, place, 0);
    uint32_t shown = CALL(Event_ShowEffect, player, id, place);

    uint32_t what = (shown & 0xffff0000u | effect->from) << 15 | EVENT_NEGATE_PLACE;
    CALL(Event_Post, what, effect->place, 1, 0);
    FIELD(uint8_t, effect, 4) |= 0x0e;
    return 0;
}

GAME_FN(0x583f30, CDECLCALL, uint16_t, Run_Nothing, (void))
{
    return 0;
}

/* sets the hint when the cursor is on the table */
GAME_FN(0x5929d0, CDECLCALL, void, Hint_WrongTarget, (void)) {
    int32_t place = GAME_VAR(int32_t, ADDR(Cursor_Place));
    if (place >= 0 && place < 12) {
        CALL(Hint_Set, 9);
    }
}

GAME_FN(0x5929f0, CDECLCALL, uint32_t, Effect_PushPlace, (uint32_t effect, uint32_t player, uint32_t place)) {
    uint32_t card = PLACE_OF(player, place)->card.word;
    uint32_t target = (Card_Serial(card) << 8) | ((place & 0xf) << 4) | (player & 0xf);
    return CALL(Effect_PushTarget, effect, target);
}

/* puts any word down as the next target */
GAME_FN(0x592a50, CDECLCALL, void, Effect_PushTarget, (Effect *effect, uint32_t target)) {
    if (!effect)
        return;
    effect->targets[effect->target_count] = (uint16_t)target;
    effect->target_count++;
}

GAME_FN(0x592a90, CDECLCALL, uint32_t, Effect_AddTarget, (Effect *effect, uint32_t player, uint32_t place)) {
    if (effect->player == SEATS.viewer)
        CALL(Sound_PlayMenu, 1);

    int32_t p = (int32_t)place;
    int32_t row = p / 5;
    int32_t column = p % 5;

    uint32_t target = ((uint32_t)(uint8_t)column << 8) | (uint8_t)((uint32_t)row * 5u);
    uint32_t from = ((uint32_t)row & 0xffff0000u) |
                    (((uint32_t)effect->from << 15) & 0xffffu) | 8u;

    CALL(Event_Post, from, player, target, 0);
    return CALL(Effect_PushPlace, effect, player, place);
}

GAME_FN(0x592b00, CDECLCALL, uint32_t, Ask_ConfirmTarget,
        (Effect *effect, uint32_t player, uint32_t place)) {
    if (!IS_COMPUTER(effect->player) && !CALL(Pick_IsConfirmed))
        return 0;
    CALL(Effect_AddTarget, effect, player, place);
    return 1;
}

GAME_FN(0x592b50, CDECLCALL, uint32_t, Effect_HasTarget,
        (const Effect *effect, uint32_t low, uint32_t high)) {
    if (effect->target_count == 0)
        return 0;
    uint32_t target = ((high & 0xff) << 8) | (low & 0xff);
    for (uint32_t i = 0; i < effect->target_count; i++) {
        if (CALL(Effect_GetTarget, effect, i) == target)
            return 1;
    }
    return 0;
}

GAME_FN(0x59dbe0, CDECLCALL, int32_t, Effect_Find, (uint32_t card_id)) {
    uint16_t kind = (uint16_t)CALL(Card_Kind, card_id);
    uint16_t mid_kind = Effect_MiddleKind;
    int32_t lo = 0;
    int32_t hi = 0x1ba;
    int32_t mid = 0xdd;
    for (;;) {
        if (kind == mid_kind) return mid;
        if (lo == hi) return -1;
        if (kind > mid_kind) lo = mid;
        if (kind < mid_kind) hi = mid;
        if ((hi + lo) / 2 == mid) lo = hi;
        mid = (hi + lo) / 2;
        mid_kind = FIELD(uint16_t, (void *)ADDR(Effect_Kind), mid * 0x18);
    }
}

GAME_FN(0x59dc50, CDECLCALL, uint32_t, Effect_IsTarget, (uint16_t *card, uint32_t player, uint32_t place)) {
    if (card == 0) return 0;
    int32_t entry = (int32_t)CALL(Effect_Find, (uint32_t)*card);
    if (entry < 0) return 1;
    uint32_t target_fn = FIELD(uint32_t, (void *)ADDR(Effect_TargetFn), (uint32_t)entry * 0x18);
    if (target_fn == 0) return 1;
    uint32_t spot = TABLE_SPOT(player & 0xff, place & 0xff);
    return CALL_CDECL(target_fn, (uint32_t)card, spot);
}

GAME_FN(0x59dca0, CDECLCALL, int32_t, Effect_CountTargets, (Effect *effect)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 0;
    }

    uint32_t target_fn = GAME_VAR(uint32_t, ADDR(Effect_TargetFn) + (uint32_t)index * 0x18);
    if (target_fn == 0) {
        return 0;
    }

    int32_t count = 0;
    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t place = 0; place <= PLACE_FIELD; place++) {
            if (CALL_CDECL(target_fn, effect, TABLE_SPOT(player, place)) != 0) {
                count++;
            }
        }
    }
    return count;
}

GAME_FN(0x59dd20, CDECLCALL, int32_t, Effect_CountTargetsOf, (Effect *effect, uint32_t sel)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 0;
    }

    uint32_t target_fn = GAME_VAR(uint32_t, ADDR(Effect_TargetFn) + (uint32_t)index * 0x18);
    if (target_fn == 0) {
        return 0;
    }

    int32_t count = 0;
    uint32_t low = sel & 0xff;
    for (uint32_t place = 0; place <= PLACE_FIELD; place++) {
        if (CALL_CDECL(target_fn, effect, TABLE_SPOT(low, place)) != 0) {
            count++;
        }
    }
    return count;
}

GAME_FN(0x59dd90, CDECLCALL, uint32_t, Effect_CanActivate, (Effect *effect, uint32_t arg2, uint32_t arg3)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 0;
    }

    uint32_t condition_fn = GAME_VAR(uint32_t, ADDR(Effect_ConditionFn) + (uint32_t)index * 0x18);
    uint32_t target_fn = GAME_VAR(uint32_t, ADDR(Effect_TargetFn) + (uint32_t)index * 0x18);
    if (condition_fn != 0) {
        int32_t result = (int32_t)CALL_CDECL(condition_fn, effect, arg2, arg3);
        if (result == 0) {
            return 0;
        }
        if (result > 1) {
            return 1;
        }
    }
    if (target_fn == 0) {
        return 1;
    }
    for (int32_t player = 0; player < 2; player++) {
        for (int32_t place = 0; place <= PLACE_FIELD; place++) {
            if (CALL_CDECL(target_fn, effect, TABLE_SPOT(player, place)) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

GAME_FN(0x59de30, CDECLCALL, uint32_t, Effect_AskCost, (Effect *effect, uint32_t arg)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 1;
    }

    uint32_t cost_fn = GAME_VAR(uint32_t, ADDR(Effect_CostFn) + (uint32_t)index * 0x18);
    if (cost_fn == 0) {
        return 1;
    }
    return CALL_CDECL(cost_fn, effect, arg);
}

GAME_FN(0x59de70, CDECLCALL, uint32_t, Effect_AskTarget, (Effect *effect, uint32_t arg)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 1;
    }

    uint32_t ask_fn = GAME_VAR(uint32_t, ADDR(Effect_AskFn) + (uint32_t)index * 0x18);
    if (ask_fn == 0) {
        return 1;
    }
    return CALL_CDECL(ask_fn, effect, arg);
}

GAME_FN(0x59deb0, CDECLCALL, uint32_t, Effect_Run, (Effect *effect, uint32_t arg)) {
    int32_t index = (int32_t)CALL(Effect_Find, effect->id);
    if (index < 0) {
        return 0;
    }

    uint32_t run_fn = GAME_VAR(uint32_t, ADDR(Effect_RunFn) + (uint32_t)index * 0x18);
    if (run_fn == 0) {
        return 0;
    }
    return CALL_CDECL(run_fn, effect, arg) & 0xffff;
}
