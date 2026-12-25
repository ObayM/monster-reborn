#include "../cards.h"
#include "../types/std.h"

/* Moves Command_State to its next low seven bit step and leaves the other bits alone */
static void AdvanceCommandState(void) {
    uint32_t state = Command_State;
    Command_State = state ^ (((state + 1) ^ state) & 0x7f);
}

/* Gives each effect object of the duel field one step; returns 1 as soon as one is still busy */
static int RunFieldEffects(void) {
    uint32_t field = (uint32_t)DuelField_Instance;
    uint32_t ref = FIELD(uint32_t, field, 0x132c);
    uint32_t end = field + 0x1330;

    if (ref != FIELD(uint32_t, field, 0x1330)) {
        do {
            uint32_t obj = FIELD(uint32_t, ref, 4);
            uint32_t vtbl = FIELD(uint32_t, obj, 0);
            uint32_t busy = CALL_THIS(FIELD(uint32_t, vtbl, 4), obj);
            if ((busy & 0xff) != 0) return 1;
            ref += 0x10;
        } while (ref != FIELD(uint32_t, end, 0));
    }
    return 0;
}

/* Plays a spell from the hand in steps: announce it, move it onto the field, then wait for the effects */
GAME_FN(0x405cb0, CDECLCALL, void, Command_PlaySpell, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t id = CALL(Card_FromKind, (uint32_t)(uint16_t)(Event_Current >> 16));
    uint32_t arg = Event_Arg2;
    uint32_t hand_index = arg & 0xff;
    uint32_t zone = (arg >> 8) & 0xff;
    uint32_t face_up = (arg >> 16) & 0xff;
    uint32_t how = arg >> 24;
    uint32_t place_base = PLACE_SPELL;

    if ((int32_t)zone >= PLACE_SPELL) zone -= PLACE_SPELL;
    if ((uint16_t)CALL(Card_Type, id) == TYPE_SPELL &&
        (uint16_t)CALL(Card_SpellIcon, id) == 2) {
        place_base = PLACE_FIELD;
        zone = 0;
    }

    uint32_t step = Command_State & 0x7f;
    if (step > 3) return;
    if (step == 0) {
        if (how == 0) {
            if (face_up == 0) {
                uint32_t kind = CALL(Card_Kind, id);
                CALL(Reaction_OnTurn, player, kind & 0xffff);
            } else {
                uint32_t kind = CALL(Card_Kind, id);
                CALL(Reaction_OnCardActivated, player, kind & 0xffff);
            }
        }
        AdvanceCommandState();
        return;
    }
    if (step == 3) {
        if (RunFieldEffects()) return;
        END_COMMAND();
        return;
    }
    if (step == 2) {
        if (face_up == 0) {
            uint32_t spot = (((zone & 0xff) << 5 | (place_base & 0x1f)) << 1) | (player & 1);
            uint32_t effect;
            uint32_t field;
            SharedRef ref;

            how = (how & 0xffff0000u) | (spot & 0xffff);
            effect = CALL(Mem_Alloc, 0x144);
            if (effect != 0) {
                effect = CALL(SetEffect_Construct, effect, id & 0xffff, (uint32_t)&how);
            }
            field = (uint32_t)DuelField_Instance;
            ref.obj = 0;
            ref.vtbl = ADDR(EffectRef_Vtable);
            ref.prev = 0;
            ref.next = 0;
            CALL_THIS(EffectRef_Vtable[1], (uint32_t)&ref);
            if (effect != 0) {
                ref.obj = (void *)effect;
                ref.prev = &ref;
                ref.next = &ref;
            }
            CALL(Vector_InsertEffectRefs, field + 0x1328, FIELD(uint32_t, field + 0x1328, 8), 1,
                (uint32_t)&ref);
            ref.vtbl = ADDR(EffectRef_Vtable);
            CALL(SharedRef_Release, (uint32_t)&ref);
            AdvanceCommandState();
            return;
        }
        if (how == 0) {
            uint32_t kind = CALL(Card_Kind, id);
            CALL(Reaction_OnCardPlayed, player, kind & 0xffff);
        }
        AdvanceCommandState();
        return;
    }

    /* Move the hand card onto the table */
    {
        uint32_t from, to, place;
        uint32_t from_arg = 0;
        uint16_t to_arg;

        if (RunFieldEffects()) return;
        CALL(Card_Copy, ADDR(Moving_Card), ADDR(Player_Hand) + 4 * (hand_index + (player & 1) * 0x351));
        from = (((hand_index | (face_up << 9)) << 6) | (player & 1) | 0x16) & 0xffff;
        to = (((((zone & 0xff) | (face_up << 9)) << 5) | (place_base & 0x1f)) << 1 | (player & 1)) & 0xffff;
        from_arg = from;
        to_arg = (uint16_t)to;
        CALL(Card_TakeAway, from & 1, (from >> 1) & 0x1f, (from >> 6) & 0xff);
        place = place_base + zone;
        CALL(Place_PutSpell, player, place, ADDR(Moving_Card), face_up);
        CALL(Command_ShowCardMove, id, (uint32_t)&from_arg, (uint32_t)&to_arg);
        if (how == 0 && face_up != 0) {
            CALL(Place_SetFlag, player, place, PLACE_FLAG_IN_USE, 1);
        }
        AdvanceCommandState();
    }
}
