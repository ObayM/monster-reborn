#include "../cards.h"
#include "../types/std.h"

/* EVENT_SHUFFLE_DECK: step 0 queues a shuffle effect, step 1 waits for it, then shuffles the deck with the event's seed */
GAME_FN(0x408b90, CDECLCALL, uint32_t, Command_ShuffleDeck, (void)) {
    uint32_t player = PLAYER;
    uint32_t seed = (uint32_t)Event_Arg1;
    seed = ((uint32_t)Event_Arg2 << 16) | seed;
    uint32_t state = STEP;

    switch (state) {
    case 0: {
        /* the deck needs at least two cards */
        if ((FIELD(uint16_t, PLAYER_OF(player), 4) & 0xff00) < 0x200) {
            uint32_t done = Command_State & ~0x4000u;
            Command_State = done;
            return done;
        }
        uint32_t effect = CALL(Mem_Alloc, 0xa4);
        if (effect)
            effect = CALL(ShuffleEffect_Construct, effect, player);
        Vector *effects = &FIELD(Vector, DuelField_Instance, 0x1328);
        SharedRef ref;
        ref.obj = NULL;
        ref.vtbl = ADDR(EffectRef_Vtable);
        ref.prev = NULL;
        ref.next = NULL;
        CALL_THIS(EffectRef_Vtable[1], &ref);
        if (effect) {
            ref.obj = (void *)effect;
            ref.prev = &ref;
            ref.next = &ref;
        }
        CALL(Vector_InsertEffectRef, effects, (uint32_t)effects->last, (uint32_t)&ref);
        ref.vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, &ref);
        uint32_t pile = CALL(CardViews_GetPile, player, PLACE_DECK);
        CALL(Pile_StartShuffle, (void *)pile);
        uint32_t word = Command_State;
        word ^= (word ^ (word + 1)) & 0x7f;
        Command_State = word;
        return word;
    }
    case 1: {
        Vector *effects = &FIELD(Vector, DuelField_Instance, 0x1328);
        SharedRef *ref = (SharedRef *)effects->first;
        SharedRef *end = (SharedRef *)effects->last;
        while (ref != end) {
            uint32_t ready = VCALL(ref->obj, 4);
            if (ready & 0xff) {
                /* the callee only writes AL; the vector's end pointer survives in the upper bits of EAX */
                return ((uint32_t)end & 0xffffff00u) | (ready & 0xff);
            }
            end = (SharedRef *)effects->last;
            ref++;
        }
        CALL(Rand_SetSeed, seed);
        CALL(Deck_Shuffle, player, 3);
        CALL(Command_RefreshDeckTop, player);
        uint32_t done = Command_State & ~0x4000u;
        Command_State = done;
        return done;
    }
    }
    return state - 1;
}
