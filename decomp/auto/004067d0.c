#include "../decomp.h"

/* Special-summons a monster from the hand, or from a pile in newer card databases, and puts it on the field. */
GAME_FN(0x4067d0, CDECLCALL, void, Command_SummonFromHand, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *from_place_slot = (uint32_t *)(frame + 0x10);
    uint32_t *from_index_slot = (uint32_t *)(frame + 0x14);
    uint32_t *player_slot = (uint32_t *)(frame + 0x18);
    uint32_t *face_up_slot = (uint32_t *)(frame + 0x1c);
    uint32_t *defense_slot = (uint32_t *)(frame + 0x20);
    uint32_t *card_slot = (uint32_t *)(frame + 0x24);
    uint32_t *zone_slot = (uint32_t *)(frame + 0x28);
    uint8_t *effect_ref = frame + 0x2c;

    uint16_t arg1 = Event_Arg1;
    uint32_t event_header = Event_Current;
    uint16_t arg3 = Event_Arg3;
    uint32_t arg2 = Event_Arg2;

    uint8_t arg1_low = (uint8_t)arg1;
    uint8_t arg1_high = (uint8_t)(arg1 >> 8);
    *from_index_slot = (uint32_t)(arg1_low >> 4);
    *from_place_slot = (uint32_t)(arg1_low & 0x0f);
    *zone_slot = (uint32_t)(arg1_high >> 4);
    *defense_slot = ((uint32_t)arg1_high >> 1) & 1u;
    *face_up_slot = (uint32_t)arg1_high & 1u;
    uint32_t player = (event_header >> 15) & 1u;
    *player_slot = player;

    uint32_t card_key = ((uint32_t)arg3 << 16) | (arg2 & 0xffffu);
    *card_slot = card_key;

    uint32_t card_from_kind = CALL(Card_FromKind, card_key & 0xfffu);
    *card_slot = (card_key & 0xfffff000u) | (card_from_kind & 0xfffu);
    uint32_t card_id = *card_slot & 0xfffu;

    uint32_t version = CALL(Duel_GetVersion);
    uint32_t from_index, from_player;
    if ((int32_t)version < 1000) {
        if (*from_place_slot == 0x0e) {
            from_player = *from_index_slot;
            from_index = 1;
        } else {
            from_index = *from_index_slot;
            from_player = *player_slot;
        }
    } else {
        if (*from_place_slot == 0x0d || *from_place_slot == 0x0c || *from_place_slot == 0x0e) {
            uint32_t source = *from_index_slot;
            *from_index_slot = 1;
            *player_slot = source;
        }
        from_index = *from_index_slot;
        from_player = *player_slot;
    }

    uint32_t state = Command_State;
    uint32_t step = state & 0x7fu;
    if (step > 4u) return;

    switch (step) {
    case 0:
        state = state ^ (((state + 1) ^ state) & 0x7fu);
        Command_State = state;
        /* fall through */
    case 1: {
        uint32_t field_base = (uint32_t)DuelField_Instance;
        uint32_t it = *(uint32_t *)(field_base + 0x132c);
        uint32_t end = *(uint32_t *)(field_base + 0x1330);
        if (it != end) {
            for (;;) {
                uint32_t object = *(uint32_t *)(it + 4);
                uint32_t vtbl = *(uint32_t *)object;
                if ((uint8_t)CALL_THIS(*(uint32_t *)(vtbl + 4), object) != 0)
                    return;
                end = *(uint32_t *)(field_base + 0x1330);
                it += 0x10;
                if (it == end) break;
            }
        }

        uint32_t orientation = ((*defense_slot & 1u) | ((*face_up_slot & 1u) << 1));
        uint32_t spot = ((orientation << 8) | (*(uint8_t *)zone_slot));
        spot = (spot << 6) | (player & 1u);
        *(uint16_t *)zone_slot = (uint16_t)spot;

        uint32_t effect = CALL(Mem_Alloc, 0x188);
        uint32_t effect_object;
        if (effect != 0) {
            effect_object = CALL(SpSummonEffect_Construct, effect, card_id, (uint32_t)zone_slot);
        } else {
            effect_object = 0;
        }

        *(uint32_t *)(effect_ref + 4) = 0;
        *(uint32_t *)(effect_ref + 0) = ADDR(EffectRef_Vtable);
        *(uint32_t *)(effect_ref + 0xc) = 0;
        *(uint32_t *)(effect_ref + 0x8) = 0;
        CALL(SharedRef_Set, (uint32_t)effect_ref, effect_object);

        uint32_t field_base2 = (uint32_t)DuelField_Instance;
        uint32_t effects = field_base2 + 0x1328;
        uint32_t insert_at = *(uint32_t *)(effects + 8);
        CALL(Vector_InsertEffectRef, effects, insert_at, (uint32_t)effect_ref);
        CALL(SharedRef_DestructEffect, (uint32_t)effect_ref);

        uint32_t field_base3 = (uint32_t)DuelField_Instance;
        uint32_t field_object = field_base3 + 0x3c;
        uint32_t field_vtbl = *(uint32_t *)field_object;
        CALL_THIS(*(uint32_t *)(field_vtbl + 0x24), field_object, card_id);

        uint32_t next_state = Command_State & 0xffffc07fu;
        next_state = next_state ^ (((next_state + 1) ^ next_state) & 0x7fu);
        Command_State = next_state;
        return;
    }
    case 2: {
        uint32_t counter = state & 0xffffff80u;
        counter += 0x80u;
        counter ^= state;
        counter &= 0x3f80u;
        state ^= counter;
        Command_State = state;
        if ((state & 0x3f80u) < 0x400u)
            return;
        state &= 0xffffc07fu;
        state = state ^ (((state + 1) ^ state) & 0x7fu);
        Command_State = state;
        return;
    }
    case 3: {
        uint32_t from_spot = (from_index & 0xffu) | ((*face_up_slot) << 9);
        from_spot = (from_spot << 5) | (*from_place_slot & 0x1fu);
        from_spot = (from_spot << 1) | (from_player & 1u);
        *(uint16_t *)from_index_slot = (uint16_t)from_spot;

        uint32_t orientation = (*defense_slot & 1u) | ((*face_up_slot & 1u) << 1);
        uint32_t spot = ((orientation << 8) | (*(uint8_t *)zone_slot));
        spot = (spot << 6) | (player & 1u);
        *(uint16_t *)from_place_slot = (uint16_t)spot;

        CALL(CardAnim_MoveToPlace, card_id, (uint32_t)from_index_slot, (uint32_t)from_place_slot);
        uint32_t next_state = Command_State;
        next_state = next_state ^ (((next_state + 1) ^ next_state) & 0x7fu);
        Command_State = next_state;
        return;
    }
    case 4: {
        uint32_t field_base = (uint32_t)DuelField_Instance;
        uint32_t it = *(uint32_t *)(field_base + 0x132c);
        uint32_t end = *(uint32_t *)(field_base + 0x1330);
        if (it != end) {
            for (;;) {
                uint32_t object = *(uint32_t *)(it + 4);
                uint32_t vtbl = *(uint32_t *)object;
                if ((uint8_t)CALL_THIS(*(uint32_t *)(vtbl + 4), object) != 0)
                    return;
                end = *(uint32_t *)(field_base + 0x1330);
                it += 0x10;
                if (it == end) break;
            }
        }
        CALL(Hand_CloseGaps, player);
        CALL(Place_PutMonster, player, *zone_slot, (uint32_t)card_slot, *defense_slot, *face_up_slot, player);
        uint32_t end_state = Command_State;
        end_state &= 0xffffbfffu;
        Command_State = end_state;
        return;
    }
    }
    return;
}
