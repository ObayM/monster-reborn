#include "../types/duel.h"

/* Places the special summoned card, shows its arrival, then waits for the field's effects to finish. */
GAME_FN(0x40a3c0, CDECLCALL, uint32_t, Command_SpecialSummon, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t packed = GAME_VAR(uint8_t, 0xa550a3);
    uint32_t player = Event_Current & 0xffffu;
    uint32_t zone = packed >> 4;
    uint32_t defense = (packed >> 1) & 1u;
    uint32_t face_up = packed & 1u;

    *(volatile uint32_t *)(frame + 0x0c) = zone;
    *(volatile uint32_t *)(frame + 0x18) = defense;
    *(volatile uint32_t *)(frame + 0x14) = face_up;

    uint32_t card = ((uint32_t)Event_Arg3 << 16) | (Event_Arg2 & 0xffffu);
    *(volatile uint32_t *)(frame + 0x10) = card;

    player >>= 15;

    uint32_t converted = CALL(Card_FromKind, card & 0xfffu);
    uint32_t old_card = *(volatile uint32_t *)(frame + 0x10);
    card = (old_card & 0xfffff000u) | (converted & 0xfffu);
    *(volatile uint32_t *)(frame + 0x10) = card;
    uint32_t id = card & 0xfffu;

    uint32_t state = Command_State;
    uint32_t step = state & 0x7fu;

    if (step > 3) return step;

    switch (step) {
    case 0: {
        uint32_t placed_zone = *(volatile uint32_t *)(frame + 0x0c);
        uint32_t defense_now = *(volatile uint32_t *)(frame + 0x18);
        uint32_t face_up_now = *(volatile uint32_t *)(frame + 0x14);
        CALL(Place_PutMonster, player, placed_zone, (uint32_t *)(frame + 0x10), defense_now, face_up_now);

        placed_zone = *(volatile uint32_t *)(frame + 0x0c);
        uint32_t state_addr = ADDR(Place_State) + 0x90u * placed_zone + 0xd44u * (player & 1u);
        GAME_VAR(uint32_t, state_addr) |= (1u << PLACE_FLAG_SPECIAL_SUMMONED) | (1u << PLACE_FLAG_POSITION_LOCKED);

        uint32_t slot = CALL(Card_At, player, placed_zone, 0);
        uint32_t player_offset = 0xd44u * (player & 1u);

        uint32_t old_word = GAME_VAR(uint32_t, slot);
        uint32_t serial = GAME_VAR(uint8_t, ADDR(Player_SummonCount) + player_offset);
        uint32_t face = *(volatile uint8_t *)(frame + 0x14);

        uint32_t new_word = (old_word & 0x80ffffffu) | ((serial & 0x7fu) << 24);
        GAME_VAR(uint32_t, slot) = new_word;
        GAME_VAR(uint16_t, ADDR(Player_SummonCount) + player_offset) =
            (uint16_t)(GAME_VAR(uint16_t, ADDR(Player_SummonCount) + player_offset) + 1u);

        uint32_t defense_bit = *(volatile uint8_t *)(frame + 0x18);
        uint32_t position = ((face << 1) | (defense_bit & 1u)) & 0xffu;
        uint32_t spot = (position << 8) | *(volatile uint8_t *)(frame + 0x0c);
        spot = (spot << 6) | (player & 1u);
        *(volatile uint16_t *)(frame + 0x18) = (uint16_t)spot;

        uint32_t object = CALL(Mem_Alloc, 0x188);
        uint32_t effect;
        if (object == 0) {
            effect = 0;
        } else {
            effect = CALL(SpSummonEffect_Construct, (void *)object, id, (uint32_t *)(frame + 0x18));
        }

        uint32_t field = (uint32_t)DuelField_Instance;

        volatile uint32_t *ref = (volatile uint32_t *)(frame + 0x1c);
        ref[1] = 0;
        ref[0] = ADDR(EffectRef_Vtable);
        ref[3] = 0;
        ref[2] = 0;

        CALL(SharedRef_Set, (void *)(frame + 0x1c), effect);

        uint32_t end = GAME_VAR(uint32_t, field + 0x1330u);
        CALL(Vector_InsertEffectRef, (void *)(field + 0x1328u), end, (uint32_t *)(frame + 0x1c));

        CALL(SharedRef_DestructEffect, (void *)(frame + 0x1c));

        uint32_t field2 = (uint32_t)DuelField_Instance;
        uint32_t vtbl = GAME_VAR(uint32_t, field2 + 0x3cu);
        uint32_t fn = GAME_VAR(uint32_t, vtbl + 0x24u);
        CALL_THIS(fn, (void *)(field2 + 0x3cu), id);

        uint32_t next = Command_State & 0xffffc07fu;
        next = next ^ (((next + 1u) ^ next) & 0x7fu);
        Command_State = next;
        return next;
    }
    case 1: {
        uint32_t current = state;
        uint32_t changed = (current & 0xffffff80u) + 0x80u;
        changed ^= current;
        changed &= 0x3f80u;
        current ^= changed;
        Command_State = current;
        if ((current & 0x3f80u) >= 0x400u) {
            uint32_t next = current & 0xffffc07fu;
            next = next ^ (((next + 1u) ^ next) & 0x7fu);
            Command_State = next;
        }
        return current & 0x3f80u;
    }
    case 2: {
        uint32_t position = (((face_up & 0xffu) << 1) | ((defense & 0xffu) & 1u)) & 0xffu;
        uint32_t spot = (position << 8) | (zone & 0xffu);
        spot = (spot << 6) | (player & 1u);
        *(volatile uint16_t *)(frame + 0x0c) = (uint16_t)spot;

        CALL(CardAnim_Summon, id, (uint32_t *)(frame + 0x0c));

        uint32_t current = Command_State;
        current = current ^ (((current + 1u) ^ current) & 0x7fu);
        Command_State = current;
        return current;
    }
    default: {
        uint32_t field = (uint32_t)DuelField_Instance;
        uint32_t cursor = GAME_VAR(uint32_t, field + 0x132cu);
        uint32_t end = GAME_VAR(uint32_t, field + 0x1330u);
        if (cursor == end) {
            uint32_t current = Command_State & 0xffffbfffu;
            Command_State = current;
            return end;
        }
        for (;;) {
            uint32_t object = GAME_VAR(uint32_t, cursor + 4u);
            uint32_t vtbl = GAME_VAR(uint32_t, object);
            uint32_t fn = GAME_VAR(uint32_t, vtbl + 4u);
            uint32_t result = CALL_THIS(fn, (void *)object);
            if ((result & 0xffu) != 0) return result;
            end = GAME_VAR(uint32_t, field + 0x1330u);
            cursor += 0x10u;
            if (cursor == end) break;
        }
        uint32_t current = Command_State & 0xffffbfffu;
        Command_State = current;
        return end;
    }
    }
}
