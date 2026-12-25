#include "../types/std.h"

/* the three fusion material cards fly together and the fused monster appears on the field;
 * every step first waits until none of the effects shown on the field is still busy */
GAME_FN(0x408270, CDECLCALL, uint32_t, Command_ShowThreeCards, (void)) {
    uint32_t current = Event_Current;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t id = CALL(Card_FromKind, (current >> 16) & 0xffff) & 0xffff;
    uint32_t step = Command_State & 0x7f;

    /* step 0: announce the fusion */
    if (step == 0) {
        uint32_t kind = CALL(Card_Kind, id) & 0xffff;
        CALL(Reaction_PlayLine08, player, kind);
        uint32_t state = Command_State;
        state ^= ((state + 1) ^ state) & 0x7f;      /* on to the next step */
        Command_State = state;
        return state;
    }

    uint32_t field = (uint32_t)DuelField_Instance;

    if (step != 1) {
        for (uint32_t node = *(uint32_t *)(field + 0x132c);
             node != *(uint32_t *)(field + 0x1330); node += 0x10) {
            uint32_t object = *(uint32_t *)(node + 4);
            uint32_t vtable = *(uint32_t *)object;
            uint32_t busy = CALL_THIS(*(uint32_t *)(vtable + 4), object);
            if ((uint8_t)busy != 0) return busy;
        }
        uint32_t state = Command_State & ~0x4000u;      /* the command is done */
        Command_State = state;
        return state;
    }

    /* step 1: create the fused monster's effect and hang it on the field */
    for (uint32_t node = *(uint32_t *)(field + 0x132c);
         node != *(uint32_t *)(field + 0x1330); node += 0x10) {
        uint32_t object = *(uint32_t *)(node + 4);
        uint32_t vtable = *(uint32_t *)object;
        uint32_t busy = CALL_THIS(*(uint32_t *)(vtable + 4), object);
        if ((uint8_t)busy != 0) return busy;
    }

    uint32_t memory = CALL(Mem_Alloc, 0xc4);
    uint32_t effect = 0;
    if (memory != 0) {
        uint32_t third = Event_CardId2;
        uint32_t second = Event_CardId1;
        uint32_t first = Event_CardId0;
        effect = CALL(FusionEffect_Construct, memory, player, id, first, second, third);
    }

    field = (uint32_t)DuelField_Instance;
    uint32_t views = field + 0x1328;

    SharedRef ref;
    ref.obj = 0;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.prev = 0;
    ref.next = 0;

    CALL_FAST(EffectRef_Vtable[1], &ref, field);

    if (effect != 0) {
        ref.obj = (void *)effect;
        ref.prev = &ref;
        ref.next = &ref;
    }

    uint32_t end = *(uint32_t *)(views + 8);
    CALL(Vector_InsertEffectRef, views, end, &ref);

    ref.vtbl = ADDR(EffectRef_Vtable);
    CALL(SharedRef_Release, &ref);

    uint32_t state = Command_State;
    state ^= ((state + 1) ^ state) & 0x7f;      /* on to the next step */
    Command_State = state;
    return state;
}
