#include "../types/events.h"
#include "../types/summon.h"

/* moves the summon on to its next step */
static uint32_t summon_next_step(void) {
    uint16_t state = Summon_State;
    uint32_t stepped = (uint32_t)(state & 0xffe0) + 0x20;
    Summon_State = (uint16_t)(state ^ (((uint16_t)stepped ^ state) & 0xfe0));
    return 0;
}

/* the descriptor of the summoned card's flip effect, as Effect_Queue wants it */
static uint32_t flip_effect_word(void) {
    uint32_t target = Summon_Target;
    return (((target & 0x3e) | (target << 16) | 0x1840) << 15) | (uint32_t)Summon_Card;
}

/* one step of a flip summon: turn the card up, then run what its flip and summon effects do */
GAME_FN(0x5ac990, THISCALL, uint32_t, Summon_StepFlip, (uint32_t spot)) {
    uint32_t slot = spot & 0xffff;
    switch ((Summon_State >> 5) & 0x7f) {
    case 0: {
        uint32_t kind = CALL(Card_Kind, Summon_Card);
        uint32_t target = Summon_Target;
        CALL(Event_Post, (target << 15) | EVENT_SUMMON_VOICE, kind, 0, SUMMON_FLIP);
        target = Summon_Target;
        uint32_t player = target & 1;
        uint32_t place = (target >> 1) & 0x1f;
        if (!PLACE_OF(player, place)->defense) {
            CALL(Event_Post, (target << 15) | EVENT_TURN_OVER, place, 1, 2);
            Summon_WasDefense &= 0xff00;
        } else {
            CALL(Event_Post, (target << 15) | EVENT_SWITCH_POSITION, place, 1, 1);
            Summon_WasDefense = (Summon_WasDefense & 0xff01) | 1;
        }
        return summon_next_step();
    }
    case 1: {
        uint32_t toon = CALL(Card_IsToon, Summon_Card);
        uint32_t place = (Summon_Target >> 1) & 0x1f;
        uint32_t kind = CALL(Card_Kind, Summon_Card);
        uint32_t target = Summon_Target;
        CALL(Event_Post, (target << 15) | EVENT_SHOW_SUMMON, kind, place, toon ? 2 : 1);
        return summon_next_step();
    }
    case 2: {
        if ((uint16_t)CALL(Card_Level, Summon_Card) < 3) {
            int32_t fans = (int32_t)CALL(Field_CountActiveBoth, KIND_GOBLIN_FAN);
            if (fans > 0) {
                uint32_t target = Summon_Target;
                CALL(Event_Post, (target << 15) | EVENT_SHOW_WORKING, KIND_GOBLIN_FAN, 1, 0);
                uint32_t card = Summon_Card;
                target = Summon_Target;
                int32_t opponents_fans = (int32_t)CALL(Field_CountActive, 1 - (target & 1), KIND_GOBLIN_FAN);
                target = Summon_Target;
                CALL(Place_Destroy, target & 1, (target >> 1) & 0x1f, opponents_fans > 0 ? 1 : 0, card);
                return 1;
            }
        }
        return summon_next_step();
    }
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return CALL(Summon_AskNegate, 0x21);
    case 8: {
        uint32_t target = Summon_Target;
        uint32_t place = (target >> 1) & 0x1f;
        if (PLAYERS[target & 1].places[place].card.id == 0)
            return 1;

        CALL(Event_Post, (target << 15) | EVENT_MARK_SUMMONED, place, Summon_How, 0);

        target = Summon_Target;
        CALL(Place_ChangeFlag, target & 1, (target >> 1) & 0x1f, PLACE_FLAG_POSITION_LOCKED, 1);

        target = Summon_Target;
        CALL(Field_RunJenis, target & 1, (target >> 1) & 0x1f);

        /* the spot the effect comes from, with the summoned card's serial number in it */
        target = Summon_Target;
        uint32_t high = (((target >> 15) & 1) << 4) | ((target >> 1) & 0xf);
        high = ((high << 1) | (target & 1)) & 0xff;
        uint32_t from = ((slot & 0xc0ff) | (high << 8)) & 0xffff;
        uint32_t serial = Card_Serial(PLAYERS[target & 1].places[(target >> 1) & 0x1f].card.word);
        from = (from ^ ((serial ^ from) & 0xff)) & 0xffff;

        uint32_t kind = CALL(Card_Kind, Summon_Card) & 0xffff;

        int queue_it = 0;
        if (kind > KIND_SENJU_OF_THE_THOUSAND_HANDS) {
            if (kind == KIND_SONIC_BIRD || kind == KIND_BERFOMET || kind == KIND_COPYCAT || kind == KIND_BLIZZARD_DRAGON)
                queue_it = 1;
        } else if (kind == KIND_SENJU_OF_THE_THOUSAND_HANDS) {
            queue_it = 1;
        } else if (kind > KIND_THE_FANG_OF_CRITIAS) {
            if (kind == KIND_TOTAL_DEFENSE_SHOGUN) {
                uint32_t defender = Summon_Target;
                if (!(defender & 0x8000))
                    CALL(Monster_SwitchPositionBy, defender & 1, (defender >> 1) & 0x1f, 0, 0, 0);
            }
        } else if (kind == KIND_THE_FANG_OF_CRITIAS) {
            queue_it = 1;
        } else if (kind == KIND_CRASS_CLOWN) {
            if ((uint8_t)Summon_WasDefense != 0)
                queue_it = 1;
        } else if (kind == KIND_DARK_MAGICIAN_KNIGHT) {
            queue_it = 1;
        }

        if (queue_it) {
            uint32_t desc = flip_effect_word();
            CALL(Effect_Queue, desc, from & 0xff, from);
        }

        if (CALL(Card_HasFlipEffect, Summon_Card, 0) != 0) {
            uint32_t desc = flip_effect_word();
            if (CALL(Effect_CanQueue, desc, from & 0xff, from) != 0) {
                uint32_t flip_kind = CALL(Card_Kind, Summon_Card);
                uint32_t flipped = Summon_Target;
                CALL(Event_Post, (flipped << 15) | EVENT_FLIP_VOICE, flip_kind, 0, 0);
                CALL(Effect_Queue, desc, from & 0xff, from);
            }
        }
        return summon_next_step();
    }
    default:
        return 1;
    }
}
