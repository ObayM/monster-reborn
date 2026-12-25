#include "../types/events.h"

/* One substep of a fight: the attacked monster is turned face up if it was set, its flip
 * effect and the cards that answer to a flip get their turn, then on to the next substep. */

static uint32_t table_read32(uint32_t offset) {
    return GAME_VAR(uint32_t, ADDR(Place_Card) + offset);
}

static uint16_t table_read16(uint32_t offset) {
    return GAME_VAR(uint16_t, ADDR(Place_Card) + offset);
}

static uint8_t table_read8(uint32_t offset) {
    return GAME_VAR(uint8_t, ADDR(Place_Card) + offset);
}

/* on to the battle's next substep, leaving the phase's own step beside it alone */
static void advance_state(void) {
    uint32_t next = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
    uint8_t substep = GAME_VAR(uint8_t, ADDR(Duel_PhaseStep));
    next = next + 1u;
    uint32_t changed = (next ^ (uint32_t)substep) & 0xffu;
    Duel_PhaseStep = (uint16_t)(Duel_PhaseStep ^ (uint16_t)changed);
}

GAME_FN(0x5a22c0, CDECLCALL, uint32_t, BattleStep_FlipTarget, (void)) {
    uint32_t state = Battle_State;
    uint16_t flags = (uint16_t)state;

    uint32_t attacker_player = flags & 1u;
    uint32_t target_player = (flags >> 1) & 1u;
    uint32_t attacker_place = (flags >> 8) & 7u;
    uint32_t target_place = (flags >> 11) & 7u;

    uint32_t attacker_offset = attacker_place * 0x90u + attacker_player * 0xd44u;
    uint32_t attacker_card = table_read32(attacker_offset);
    uint32_t attacker_id = attacker_card & 0xfffu;

    uint32_t target_offset = target_place * 0x90u + target_player * 0xd44u;
    uint32_t target_card = table_read32(target_offset);
    uint32_t target_id = target_card & 0xfffu;

    uint32_t spots = (((target_place << 8) | target_player) << 16) |
                     ((attacker_place << 8) | attacker_player);

    uint32_t substep = GAME_VAR(uint8_t, ADDR(Duel_PhaseStep));

    switch (substep) {
    case 0:
        CALL(Duel_ChangeFlag, DUEL_FLAG_IN_DAMAGE, 1u);
        {
            uint32_t now = Battle_State;
            uint32_t number = (now << 15) | EVENT_MARK_ATTACKED;
            uint32_t place = (uint32_t)Battle_Places & 7u;
            CALL(Event_Post, number, place, 1u, 0u);
        }
        break;

    case 1:
        {
            uint8_t now = GAME_VAR(uint8_t, ADDR(Battle_State));
            Battle_FlippedCard = 0;
            if ((now & 4u) == 0 && (table_read8(target_offset + 6u) & 2u) == 0) {
                uint32_t state_now;
                uint16_t flags_now;
                uint32_t player, place, offset, card;

                CALL(Place_TurnOver, target_player, target_place, 0u, 0u);

                state_now = Battle_State;
                flags_now = (uint16_t)state_now;
                player = (flags_now >> 1) & 1u;
                place = (flags_now >> 11) & 7u;
                offset = place * 0x90u + player * 0xd44u;
                card = (uint32_t)(table_read16(offset) & 0xfffu);
                CALL(Event_ShowFlip, player, card);

                state_now = Battle_State;
                flags_now = (uint16_t)state_now;
                player = (flags_now >> 1) & 1u;
                place = (flags_now >> 11) & 7u;
                offset = place * 0x90u + player * 0xd44u;
                card = (uint32_t)(table_read16(offset) & 0xfffu);
                Battle_FlippedCard = (uint16_t)card;
            }
        }
        break;

    case 2:
        {
            /* the attacker's effect that makes itself ready when it fights */
            uint32_t attacker_serial = ((attacker_card >> 12) & 1u) +
                                       ((attacker_card >> 24) & 0x7fu) * 2u;
            if (CALL(Card_IsProhibited, attacker_id, attacker_serial) == 0) {
                if ((uint16_t)CALL(Card_Kind, attacker_id) == KIND_GOBLIN_ELITE_ATTACK_FORCE) {
                    uint32_t now = Battle_State;
                    uint32_t number = (now << 15) | EVENT_SET_EFFECT_READY;
                    uint32_t place = (uint32_t)Battle_Places & 7u;
                    CALL(Event_Post, number, place, 0u, 0u);
                }
            }

            if ((GAME_VAR(uint8_t, ADDR(Battle_State)) & 4u) == 0) {
                uint32_t now = Battle_State;
                uint16_t now_flags = (uint16_t)now;
                uint32_t player = (now_flags >> 1) & 1u;
                uint32_t place = (now_flags >> 11) & 7u;
                uint32_t offset = place * 0x90u + player * 0xd44u;
                uint32_t card = table_read32(offset);
                uint32_t serial = ((card >> 12) & 1u) + ((card >> 24) & 0x7fu) * 2u;

                /* Big Shield Gardna: while in defense position, the attack is turned back */
                if (CALL(Card_IsProhibited, target_id, serial) == 0) {
                    if ((uint16_t)CALL(Card_Kind, target_id) == KIND_BIG_SHIELD_GARDNA) {
                        now = Battle_State;
                        now_flags = (uint16_t)now;
                        player = (now_flags >> 1) & 1u;
                        place = (now_flags >> 11) & 7u;
                        offset = place * 0x90u + player * 0xd44u;

                        if ((table_read8(offset + 6u) & 1u) != 0) {
                            uint32_t spot = (place << 8) | player;
                            uint32_t id = (uint32_t)(table_read16(offset) & 0xfffu);
                            CALL(Event_AddLink, player, id, spot, LINK_MARK);
                        }
                    }
                }
            }

            if ((GAME_VAR(uint8_t, ADDR(Battle_State)) & 0x40u) != 0) {
                return 1u;
            }
        }
        break;

    case 3:
        {
            /* the target changed hands during the fight: its flip effect comes */
            uint8_t now = GAME_VAR(uint8_t, ADDR(Battle_State));
            uint8_t old_target = (uint8_t)(flags >> 1);

            if ((now & 4u) == 0 && (((old_target ^ now) & 1u) != 0)) {
                uint32_t card = (uint32_t)(table_read16(target_offset) & 0xfffu);
                uint32_t kind = (uint16_t)CALL(Card_Kind, card);
                int use_effect = 0;

                if (kind > KIND_ANCIENT_LAMP) {
                    if (kind == KIND_MAGICIANS_VALKYRIA) {
                        use_effect = 1;
                    }
                } else if (kind == KIND_ANCIENT_LAMP || kind == KIND_BLAST_SPHERE || kind == KIND_KISEITAI) {
                    if (Battle_FlippedCard != 0) {
                        use_effect = 1;
                    }
                }

                if (use_effect) {
                    uint32_t state_now = Battle_State;
                    uint16_t flags_now = (uint16_t)state_now;
                    uint32_t player = (flags_now >> 1) & 1u;
                    uint32_t place = (flags_now >> 11) & 7u;
                    uint32_t offset = place * 0x90u + player * 0xd44u;
                    uint32_t target_now = table_read32(offset);
                    uint32_t serial = ((target_now >> 12) & 1u) + ((target_now >> 24) & 0x7fu) * 2u;
                    uint32_t effect = (((((flags_now & 0xfffeu) << 14) | place | 0x2620u) << 16) |
                                       (target_now & 0xfffu));
                    CALL(Effect_Queue, effect, serial, spots);
                }
            }

            {
                uint32_t turn_player = (uint32_t)Duel_Phase & 1u;
                CALL(Trigger_Post, turn_player, 0x13u, spots);
            }
        }
        break;

    default:
        return 1u;
    }

    advance_state();
    return 0u;
}
