/* Effects on attacks, positions and set cards */
#include "../../cards.h"
#include "../../types/cursor.h"

/* Stop Defense: turns the target monster back into attack position */
GAME_FN(0x584930, CDECLCALL, uint16_t, Run_StopDefense, (Effect *effect))
{
    uint32_t target = (uint32_t)effect;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;
    uint32_t player = target & 0xff, place = target >> 8 & 0xff;
    if (!CALL(Effect_GetsPastBigShieldGardna, effect, player, place)) return 0;
    Place *there = PLACE_OF(player, place);
    if (there->defense) CALL(Effect_SwitchPosition, effect, player, place, !there->face_up, 1);
    return 0;
}

/* Dragon Capture Jar: turns every face-up dragon on the field into defense position */
GAME_FN(0x5849d0, CDECLCALL, uint16_t, Run_DragonCaptureJar, (Effect *effect)) {
    if (effect->negated || PLACE_OF(effect->player, effect->place)->card.id != effect->id) return 0;
    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t place = 0; place < 5; place++) {
            Place *there = PLACE_OF(player, place);
            if (!there->defense && there->face_up && there->card.id
                && (uint16_t)CALL(Monster_Race, player, place) == 1)
                CALL(Effect_SwitchPosition, effect, player, place, 0, 0);
        }
    return 0;
}

/* Swords of Revealing Light: at its step, turn the opponent's face-down monsters face up */
GAME_FN(0x585170, CDECLCALL, uint16_t, Run_SwordsOfRevealingLight, (Effect *effect)) {
    if (effect->negated || Ask_RunStep != 0x80)
        return 0;

    for (uint32_t place = 0; place < 5; place++) {
        uint32_t side = 1 - effect->player;
        Place *slot = PLACE_OF(side, place);
        if (slot->card.id != 0 && !slot->face_up)
            CALL(Place_TurnOverBy, effect, side, place, 1);
    }
    return 0x7f;
}

/* Dark Piercing Light: turn the opponent's face-down monsters face up */
GAME_FN(0x5852a0, CDECLCALL, uint16_t, Run_DarkPiercingLight, (Effect *effect)) {
    if (effect->negated)
        return 0;

    for (uint32_t place = 0; place < 5; place++) {
        uint32_t side = 1 - effect->player;
        Place *slot = PLACE_OF(side, place);
        if (slot->card.id != 0 && !slot->face_up)
            CALL(Place_TurnOverBy, effect, side, place, 1);
    }
    return 0;
}

/* relays a chosen place as an event, then posts the reply it gets back as an effect */
GAME_FN(0x585310, CDECLCALL, uint64_t, Run_LegendaryKnights, (Effect *effect)) {
    uint32_t spot = EFFECT_AT(effect);    /* the player in bit 0, the place in bits 1 to 5 */
    uint64_t reply = CALL64(Event_Post, (spot << 15) | EVENT_SET_EFFECT_READY, (spot >> 1) & 0x1f, 0, 0);
    uint32_t message = ((uint32_t)(reply >> 32) & 0xffff0000u) | ((spot & 1) << 15) | EVENT_CANCEL_ATTACK_POINTS;
    return CALL64(Event_Post, message, 0, 0, 0) & 0xffffffffffff0000ULL;
}

/* ties the target to this card */
GAME_FN(0x586ef0, CDECLCALL, uint16_t, Run_HoldTarget, (Effect *effect)) {
    uint32_t target = (uint32_t)effect;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;

    uint32_t player = effect->player, place = effect->place;
    if (!PLACE_OF(player, place)->card.id) return 0;
    if (PLACE_OF(target & 1, (target >> 8) & 0xff)->card.id)
        CALL(Event_AddLink, player, place << 8 | player, target, LINK_TARGET);
    return 0;
}

/* Mesmeric Control: mark its card, remembering whether the turn player is the one the card belongs to */
GAME_FN(0x588380, CDECLCALL, uint32_t, Run_MesmericControl, (Effect *effect)) {
    uint32_t player = effect->targets[0] & 1;

    if (effect->negated)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;

    uint32_t from = ((uint32_t)(uintptr_t)effect & 0xffff0000u) | effect->id;
    uint32_t mark = LINK_MARK | (TURN_OF != player) << 4;
    return CALL(Player_AddMark, player, from, mark) & 0xffff0000u;
}

/* Enemy Controller: switches the target monster's battle position */
GAME_FN(0x589400, CDECLCALL, uint16_t, Run_EnemyController, (uint32_t effect_word)) {
    Effect *effect = (Effect *)effect_word;
    if (effect->negated) {
        return 0;
    }
    if (CALL(Effect_TargetIsThere, effect, 0, &effect_word) != 0) {
        uint32_t target = effect_word;
        uint32_t target_player = target & 0xff;
        uint32_t target_place = (target >> 8) & 0xff;
        if (!PLACE_OF(target_player, target_place)->defense) {
            CALL(Effect_SwitchPosition, effect, target_player, target_place, 0, 0);
        }
    }
    return 0;
}

/* Reveals every face-down card on the table for a moment, then turns them back down */
GAME_FN(0x589480, CDECLCALL, uint32_t, Run_PeekAtFaceDown, (Effect *effect)) {
    if (effect->negated) {
        return (uint32_t)(uintptr_t)effect & 0xFFFF0000u;
    }

    int32_t shown[22];
    uint32_t pass = 0;
    do {
        /* the other player's side first, then this one's */
        uint32_t side;
        if (pass == 0) {
            side = 1u - (FIELD(uint8_t, effect, 2) & 1u);
        } else {
            side = FIELD(uint8_t, effect, 2) & 1u;
        }

        uint32_t place = 0;
        uint32_t step = 0;
        int32_t *mark = &shown[side * 11u];
        do {
            uint16_t card_id = effect->id;
            *mark = 0;
            int16_t kind = (int16_t)CALL(Card_Kind, (uint32_t)card_id);
            uint32_t offset = step + side * 0xD44u;
            /* Place_Card and Place_Flags: the card word and the flags of PLAYERS[side].places[place] */
            if (((kind != KIND_SEAL_OF_THE_ANCIENTS) || (side != (FIELD(uint8_t, effect, 2) & 1u)))
                && ((*(const uint32_t *)(uintptr_t)(ADDR(Place_Card) + offset) & 0xFFFu) != 0u)
                && ((*(const uint8_t *)(uintptr_t)(ADDR(Place_Flags) + offset) & 2u) == 0u)) {
                *mark = 1;
                CALL(Place_Reveal, side, place, 1u);
                CALL(Event_Post, EVENT_OF(side, EVENT_WAIT), 0x0Fu, 0u, 0u);
            }
            step += 0x90u;
            place++;
            mark++;
        } while (step < 0x5A1u);
        pass++;
    } while (pass < 2u);

    CALL(Event_Post, (((uint32_t)effect->from << 15) & 0xFFFFu) | 0x00F1u, 0x3Cu, 0u, 0u);

    /* this player's side first this time, and from the last place down */
    pass = 0;
    do {
        uint32_t side;
        if (pass == 0) {
            side = FIELD(uint8_t, effect, 2) & 1u;
        } else {
            side = 1u - (FIELD(uint8_t, effect, 2) & 1u);
        }
        int32_t place = 10;
        int32_t *mark = &shown[side * 11u + 10u];
        do {
            if (*mark != 0) {
                CALL(Place_Reveal, side, (uint32_t)place, 0u);
            }
            place--;
            mark--;
        } while (place > -1);
        pass++;
    } while (pass < 2u);

    return 0u;
}

GAME_FN(0x5897b0, CDECLCALL, uint16_t, Run_Waboku, (Effect *effect)) {
    if (!effect->negated)
        CALL(Player_ChangeFlag, effect->player, PLAYER_FLAG_NO_BATTLE_DAMAGE, 1);
    return 0;
}

/* Darkness Approaches: turn the target monster face down, unless Light of Intervention stops it */
GAME_FN(0x589b70, CDECLCALL, uint16_t, Run_DarknessApproaches, (Effect *effect)) {
    uint32_t slot;

    if (effect->negated)
        return 0;
    if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) != 0)
        return 0;

    slot = (uint32_t)effect;
    if (CALL(Effect_TargetIsThere, effect, 0, &slot) == 0)
        return 0;

    uint32_t spot = slot;
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t offset = place * 0x90 + (player & 1) * 0xd44;

    if ((*(uint8_t *)(ADDR(Place_Flags) + offset) & 2) != 0)
        CALL(Place_TurnOverBy, effect, player, place, 0);
    return 0;
}

/* Eye of Truth: if the card it is attached to is still in its place, change a flag of it and post that it happened */
GAME_FN(0x58a250, CDECLCALL, uint16_t, Run_EyeOfTruth, (Effect *effect)) {
    if (effect->negated)
        return 0;

    Place *place = PLACE_OF(effect->player, effect->place);

    if (place->card.id == effect->id) {
        uint32_t result = CALL(Place_ChangeFlag, effect->player, effect->place, PLACE_FLAG_IN_USE, 0);
        uint32_t message = (result & 0xffff0000u) | EVENT_OF(effect->player, KIND_SKULL_FLAME);
        CALL(Event_Post, message, KIND_WOLF, 0u, 0u);
    }
    return 0;
}

/* Marks the attack as beaten and ends the battle */
GAME_FN(0x58cf50, CDECLCALL, uint16_t, Run_NegateAttack, (Effect *effect)) {
    if (effect->negated) return 0;

    CALL(Event_Post, effect->value & 0xff ? EVENT_OF(1, EVENT_MARK_ATTACKED) : EVENT_MARK_ATTACKED,
         effect->value >> 8 & 0xff, 1, 0);
    CALL(Event_Post, EVENT_OF(effect->player, EVENT_END_BATTLE), 0, 0, 0);
    return 0;
}

/* Winged Kuriboh's effect: posts event 0x37 with its owner's player number in the message */
GAME_FN(0x58cfa0, THISCALL, uint32_t, Run_WingedKuriboh, (uint32_t self)) {
    Effect *effect = (Effect *)(uintptr_t)*(uint32_t *)((uint8_t *)guest_frame() + 4);
    uint32_t message = (self & 0xffff0000u) | effect->player << 15 | EVENT_END_BATTLE;
    return CALL(Event_Post, message, 1, 0, 0) & 0xffff0000u;
}

GAME_FN(0x58d220, CDECLCALL, uint16_t, Run_MagicArmShield, (Effect *effect, Effect *cause)) {
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    if (effect->negated) return 0;

    uint8_t step = Ask_RunStep;
    if (step == 0x7f) {
        CALL(Question_FinishFight, 1);
        return 0;
    }
    if (step != 0x80) return 0;

    if (CALL(CanUse_MirrorForce, effect, cause, 0) == 0) return 0;

    uint8_t duel_flags = GAME_VAR(uint8_t, ADDR(Duel_Flags));
    if (duel_flags & (1 << DUEL_FLAG_IN_DAMAGE)) return 0;
    if (!(duel_flags & (1 << DUEL_FLAG_ATTACK_DECLARED))) return 0;

    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) return 0;
    if (CALL(Target_OtherAttacker, effect, target) == 0) return 0;

    uint32_t player = effect->player;
    uint32_t free_zone = CALL(Field_FindFreeZone, player);
    uint32_t spot = ((free_zone & 0xff) << 8) | player;

    volatile uint32_t *spot_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x10);
    uint32_t fresh_player = effect->player;
    *spot_slot = spot;
    uint16_t card_id = effect->id;

    CALL(Event_AddLink, fresh_player, card_id, target, (player << 8) | LINK_MARK);

    uint32_t moved_to = *spot_slot;
    uint32_t move_player = effect->player;
    CALL(Place_MoveTo, move_player, target, moved_to);

    uint32_t value_lo = FIELD(uint8_t, effect, 0x10);
    uint32_t value_hi = FIELD(uint8_t, effect, 0x11);
    if (CALL(Monster_CanAttack, value_lo, value_hi, 0) == 0) return 0;

    uint32_t event_player = effect->player;
    uint32_t attacker_place = (moved_to >> 8) & 0xff;
    uint32_t event_place = FIELD(uint8_t, effect, 0x11);
    uint32_t event_number = (event_player == 0 ? 0x8000 : 0) | EVENT_ATTACK;
    CALL(Event_Post, event_number, event_place, attacker_place, event_player + 1);

    return 0x7f;
}

GAME_FN(0x58d860, CDECLCALL, uint32_t, Run_MirrorWall, (Effect *effect)) {
    uint32_t side = effect->value & 0xff;
    uint32_t idx = (effect->value >> 8) & 0xff;
    uint32_t ret = 0;

    *(uint32_t *)((uint8_t *)guest_frame() + 0x10) = side;

    if (!effect->negated) {
        uint32_t card_player = effect->player;
        uint32_t card_place = effect->place;
        Place *place = PLACE_OF(card_player, card_place);
        if (place->card.id == effect->id && side != card_player && effect->index == 0x12) {
            int32_t link = CALL(Place_FindLink, side, idx, card_player, card_place);
            if (link >= 0) {
                ret = (uint32_t)link;
            } else {
                uint32_t place_spot = TABLE_SPOT(side, idx);
                uint32_t from_spot = TABLE_SPOT(card_player, card_place);
                ret = CALL(Event_AddLink, card_player, from_spot, place_spot, LINK_WHILE_OUT);
            }
        }
    }
    return ret & 0xffff0000u;
}

GAME_FN(0x58D970, CDECLCALL, uint32_t, Run_RedirectAttack, (Effect *effect)) {
    uint32_t step = Ask_RunStep;

    if (step == 0x7f)
        return CALL(Question_FinishFight, 1) & 0xffff0000u;

    if (step == 0x80) {
        if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, 0))
            return 0;

        uint32_t target = CALL(Effect_GetTarget, effect, 0);
        uint32_t r = CALL(Event_Post, effect->player ? EVENT_ATTACK : 0x8000 | EVENT_ATTACK,
                          FIELD(uint8_t, effect, 0x11),
                          (target & 0xffff0000u) | (target >> 8 & 0xffu), (target & 0xffu) + 1);
        return (r & 0xffff0000u) | 0x7f;
    }

    return (step - 0x80u) & 0xffff0000u;
}

/* Shadow of Eyes: turns the monster it targets face up in attack position */
GAME_FN(0x58da00, CDECLCALL, uint32_t, Run_ShadowOfEyes, (Effect *effect)) {
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, 0))
        return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t spot = (target >> 8) & 0xff;
    Place *place = PLACE_OF(player, spot);

    if (!place->defense || place->face_up)
        return 0;

    return CALL(Effect_SwitchPosition, effect, player, spot, 1, 0) & 0xffff0000u;
}

/* Fairy Box: the attacked player guesses a coin toss to stop the attack */
GAME_FN(0x58da80, CDECLCALL, uint16_t, Run_FairyBox, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t from = effect->from;
    Place *place = PLACE_OF(from & 1, (from >> 1) & 0x1f);

    if (place->card.id != effect->id)
        return 0;

    uint32_t step = Ask_RunStep;

    if (step == 0x7f) {
        uint32_t toss = CALL(Rand_Range, 2);

        CALL(Event_Post, (((toss & 0xffff0000u) | from) << 15) | EVENT_TOSS_COIN, Dialog_Answer, toss,
             (from >> 1) & 0x1f);

        if (toss == Dialog_Answer)
            CALL(Event_AddLink, from & 1, TABLE_SPOT(from & 1, (from >> 1) & 0x1f),
                 FIELD(uint16_t, effect, 0x10), LINK_WHILE_OUT);
        return 0x0a;
    }

    if (step == 0x80) {
        if ((from & 0xfc0) != 0x480)
            return 0;

        uint32_t player = from & 1;
        if (FIELD(uint8_t, effect, 0x10) == player)
            return 0;

        if (IS_COMPUTER(player)) {
            Dialog_Answer = (uint16_t)CALL(Rand_Range, 2);
        } else {
            CALL(Dialog_SetText, STR(0x38, "Coin-toss Selection:"));
            CALL(Dialog_SetKind, DIALOG_COIN, 0);
        }
        return 0x7f;
    }

    return 0;
}

/* Jam Defender: lets an attack be aimed at another monster instead */
GAME_FN(0x58dbd0, CDECLCALL, uint16_t, Run_JamDefender, (Effect *effect)) {
    uint32_t step = Ask_RunStep;

    if (step == 0x7f) {
        CALL(Question_FinishFight, 1);
        return 0;
    }
    if (step != 0x80)
        return 0;

    if (effect->negated)
        return 0;

    Place *card_at = PLACE_OF(effect->player, effect->place);
    if (card_at->card.id != effect->id)
        return 0;

    uint32_t duel_flags = DUEL.flags;
    if ((duel_flags >> DUEL_FLAG_IN_DAMAGE & 1) != 0 || (duel_flags >> DUEL_FLAG_ATTACK_DECLARED & 1) == 0)
        return 0;

    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
        return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint64_t picked = CALL64(Target_JamDefender, effect, target);
    if ((uint32_t)picked == 0)
        return 0;

    CALL(Event_Post,
         EVENT_OF(FIELD(uint8_t, effect, 0x10) != 0, EVENT_ATTACK),
         FIELD(uint8_t, effect, 0x11),
         ((uint32_t)(picked >> 32) & 0xffff0000) | ((target >> 8) & 0xff),
         ((uint32_t)picked & 0xffff0000) | ((target & 0xff) + 1));
    return 0x7f;
}

/* Dark Spirit of the Silent: the attack is run again, possibly with the target's position switched */
GAME_FN(0x58dcc0, CDECLCALL, uint32_t, Run_DarkSpiritOfTheSilent, (Effect *effect)) {
    uint32_t step = Ask_RunStep;

    if (step == 0x7f)
        return CALL(Question_FinishFight, 0) & 0xffff0000;
    if (step != 0x80)
        return (step - 0x80) & 0xffff0000;

    if (effect->negated)
        return 0;

    uint32_t duel_flags = DUEL.flags;
    if ((duel_flags >> DUEL_FLAG_IN_DAMAGE & 1) != 0 || (duel_flags >> DUEL_FLAG_ATTACK_DECLARED & 1) == 0)
        return 0;

    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
        return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t target_player = target & 0xff;
    uint32_t target_place = (target >> 8) & 0xff;
    Place *target_at = PLACE_OF(target_player, target_place);

    if (!target_at->face_up)
        return 0;
    if (target_at->card.id == 0)
        return 0;

    CALL(Event_Post,
         EVENT_OF(FIELD(uint8_t, effect, 0x10) != 0, EVENT_MARK_ATTACKED),
         FIELD(uint8_t, effect, 0x11), 1, 0);
    CALL(Duel_ChangeFlag, DUEL_FLAG_ATTACK_DECLARED, 0);

    if (target_at->defense)
        CALL(Effect_SwitchPosition, effect, target_player, target_place, 0, 0);

    uint16_t attack_target = FIELD(uint16_t, effect, 0x12);
    uint32_t posted;
    if (attack_target >> 8 >= 5) {
        posted = CALL(Event_Post,
                      EVENT_OF(target_player != 0, EVENT_ATTACK_DIRECTLY),
                      target_place, 1, 0);
    } else {
        posted = CALL(Event_Post,
                      EVENT_OF(target_player != 0, EVENT_ATTACK),
                      target_place, attack_target >> 8, (attack_target & 0xff) + 1);
    }
    return (posted & 0xffff0000) | 0x7f;
}

/* Ground Collapse: while its card is still where it was played, mark the empty zones it named */
GAME_FN(0x58f3d0, CDECLCALL, uint16_t, Run_GroundCollapse, (Effect *effect))
{
    uint32_t place = EFFECT_AT(effect) >> 1 & 0x1f;
    if (FIELD(uint8_t, effect, 4) & 4 || ID(PLACE(OWNER(effect), place)) != EFFECT_ID(effect) ||
        (FIELD(uint16_t, effect, 4) & 0xe000) != 0x4000) return 0;

    for (uint8_t *target = (uint8_t *)effect->targets; target < (uint8_t *)effect->targets + 4; target += 2)
        if (!ID(PLACE(target[0], target[1])))
            CALL(Player_AddMark, target[0], (EFFECT_AT(effect) >> 1 & 0x1f) << 8 | OWNER(effect), target[1] << 8 | 2);
    return 0;
}

/* Bite Shoes: changes the position of the monster its card is equipped to */
GAME_FN(0x58f7e0, CDECLCALL, uint32_t, Run_BiteShoes, (Effect *effect))
{
    if (CALL(Effect_TargetIsThere, effect, 0, NULL) == 0) return 0;
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t result = CALL(Effect_SwitchPosition, effect, target & 0xff, (target >> 8) & 0xff, 0, 0);
    return result & 0xffff0000;
}

GAME_FN(0x5907d0, CDECLCALL, uint16_t, Run_SwitchPosition, (Effect *effect))
{
    if (effect->negated)
        return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
        return 0;
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0)
        return 0;
    if (!spot->face_up)
        return 0;
    CALL(Place_ChangeFlag, player, place, PLACE_FLAG_POSITION_LOCKED, 1);
    CALL(Effect_SwitchPosition, effect, player, place, 0, 0);
    return 0;
}
