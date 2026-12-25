#include "../types/events.h"

/* the card word lying in the place the summon puts its card into */
static uint32_t Summon_PlaceCard(uint32_t target) {
    return GAME_VAR(uint32_t, ADDR(Place_Card) + (((((target >> 1) & 0x1f) * 0x24) + ((target & 1) * 0x351)) * 4));
}

/* steps Summon_State on to the next step of the summon */
static void AdvanceSummonStep(void) {
    uint16_t state = Summon_State;
    uint16_t next = (uint16_t)(((uint32_t)state & 0xffe0) + 0x20);
    next ^= state;
    next &= 0xfe0;
    state ^= next;
    Summon_State = state;
}

/* carries a normal summon one step further: tributes, showing the card, the negate question, then its own effect */
GAME_FN(0x5abd00, THISCALL, uint32_t, Summon_StepNormal, (uint32_t ecx_in)) {
    uint16_t encoded = (uint16_t)ecx_in;
    uint32_t state = Summon_State;
    uint32_t step = (state >> 5) & 0x7f;
    uint32_t target, card, kind, from_spot, pose;

    if (step > 8) return 1;

    switch (step) {
    case 0:
        Summon_State = (uint16_t)((state & 0xf03f) | 0x20);
        /* fall through */
    case 1:
        target = Summon_Target;
        if (target & 0x4000) {
            kind = CALL(Card_Kind, Summon_Card);
            CALL(Event_Post, (Summon_Target << 15) | EVENT_SUMMON_VOICE, kind, 0,
                       ((target >> 0x1a) & 1) + ((target >> 0x19) & 1));
            target = Summon_Target;
        }
        if (target & 0x2000000) {
            CALL(Event_Post, ((target >> 0x1c) << 15) | EVENT_MARK_TRIBUTE, (target >> 0x10) & 7, 0, 0);
            target = Summon_Target;
        }
        if (target & 0x4000000) {
            CALL(Event_Post, ((target >> 0x1d) << 15) | EVENT_MARK_TRIBUTE, (target >> 0x13) & 7, 0, 0);
            target = Summon_Target;
        }
        if (target & 0x8000000) {
            CALL(Event_Post, ((target >> 0x1e) << 15) | EVENT_MARK_TRIBUTE, (target >> 0x16) & 7, 0, 0);
            target = Summon_Target;
        }
        if (target & 0x2000000) {
            CALL(Place_Tribute, (target >> 0x1c) & 1, (target >> 0x10) & 7);
            target = Summon_Target;
        }
        if (target & 0x4000000) {
            CALL(Place_Tribute, (target >> 0x1d) & 1, (target >> 0x13) & 7);
            target = Summon_Target;
        }
        if (target & 0x8000000) {
            CALL(Place_Tribute, (target >> 0x1e) & 1, (target >> 0x16) & 7);
            target = Summon_Target;
        }
        pose = (((target >> 15) & 1) << 8) | ((target >> 14) & 1);
        from_spot = ((((target >> 1) & 0x1f)) << 8) | ((target >> 6) & 0xff);
        kind = CALL(Card_Kind, Summon_Card);
        CALL(Event_Post, (Summon_Target << 15) | EVENT_HAND_TO_MONSTER, kind, from_spot, pose);
        AdvanceSummonStep();
        return 0;
    case 2:
        target = Summon_Target;
        if (!(target & 0x4000)) {
            Summon_State = (uint16_t)((state & 0xf15f) | 0x140);
            return 0;
        }
        kind = CALL(Card_Kind, Summon_Card);
        CALL(Event_Post, (Summon_Target << 15) | EVENT_SHOW_SUMMON, kind, (target >> 1) & 0x1f, 0);
        state = Summon_State;
        Summon_State = (uint16_t)((state & 0xf07f) | 0x60);
        return 0;
    case 3: case 4: case 5: case 6: case 7:
        return CALL(Summon_AskNegate, 0x20);
    }

    /* step 8: the card is on the table, mark it summoned and run what its own effect does */
    target = Summon_Target;
    card = Summon_PlaceCard(target);
    if ((card & 0xfff) == 0) return 1;
    CALL(Event_Post, (target << 15) | EVENT_MARK_SUMMONED, (target >> 1) & 0x1f,
               (card & 0xffff0000) | Summon_How, 0);
    target = Summon_Target;
    CALL(Field_RunJenis, target & 1, (target >> 1) & 0x1f);
    target = Summon_Target;
    if (!(target & 0x4000)) goto done;
    card = Summon_PlaceCard(target);
    if (CALL(Card_IsProhibited, Summon_Card,
                   ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2) != 0)
        goto done;

    /* pack where it was summoned from and the card's serial number into the value its effect gets */
    target = Summon_Target;
    {
        uint8_t spot = (uint8_t)(((((target >> 15) & 1) << 4) | ((target >> 1) & 0xf)) << 1) | (uint8_t)(target & 1);
        uint32_t value = ((uint32_t)spot << 8) | ((uint32_t)encoded & 0xc0ff);
        uint32_t serial;
        encoded = (uint16_t)value;
        card = Summon_PlaceCard(target);
        serial = (((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2) ^ (encoded & 0xff);
        serial &= 0xff;
        encoded = (uint16_t)(value ^ serial);
    }
    kind = CALL(Card_Kind, Summon_Card) & 0xffff;

    {
        int queue_effect = 0, destroy_card = 0, switch_to_defense = 0;
        if (kind > KIND_SONIC_BIRD) {
            if (kind == KIND_BERFOMET || kind == KIND_COPYCAT || kind == KIND_BLIZZARD_DRAGON) queue_effect = 1;
            else if (kind == KIND_RARE_METAL_DRAGON) destroy_card = 1;
        } else if (kind == KIND_SONIC_BIRD) {
            queue_effect = 1;
        } else if (kind < 0x31d) {
            if (kind == KIND_TOTAL_DEFENSE_SHOGUN) switch_to_defense = 1;
            else if (kind == KIND_DARK_MAGICIAN_KNIGHT || kind == KIND_THE_FANG_OF_CRITIAS) queue_effect = 1;
        } else if (kind == KIND_SENJU_OF_THE_THOUSAND_HANDS) {
            queue_effect = 1;
        } else if (kind == KIND_BERSERK_DRAGON) {
            destroy_card = 1;
        }
        if (switch_to_defense) {
            target = Summon_Target;
            if (!(target & 0x8000))
                CALL(Monster_SwitchPositionBy, target & 1, (target >> 1) & 0x1f, 0, 0, 0);
        } else if (queue_effect) {
            target = Summon_Target;
            card = Summon_PlaceCard(target);
            CALL(Effect_Queue,
                       (((target & 0x3e) | (target << 16) | 0x1440) << 15) | Summon_Card,
                       ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2,
                       (uint32_t)encoded);
        } else if (destroy_card) {
            target = Summon_Target;
            CALL(Event_ShowEffect, target & 1, (uint32_t)Summon_Card, (target >> 1) & 0x1f);
            target = Summon_Target;
            CALL(Place_Destroy, target & 1, (target >> 1) & 0x1f, 0, (uint32_t)Summon_Card);
        }
    }
done:
    AdvanceSummonStep();
    return 0;
}
