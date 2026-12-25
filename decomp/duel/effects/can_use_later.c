/* When effects of later cards can be used */
#include "../../types/battle.h"

GAME_FN(0x582200, CDECLCALL, uint32_t, CanUse_Copycat, (void)) {
    return 2;
}

/* needs an attack-position monster on the other side, in main phase 1 */
GAME_FN(0x582210, CDECLCALL, uint32_t, CanUse_Makiu, (Effect *effect)) {
    if (DUEL.phase.phase != PHASE_MAIN1)
        return 0;
    return (int32_t)CALL(Field_CountMonstersIf, 1 - effect->player, 1, 0) > 0;
}

GAME_FN(0x582250, CDECLCALL, uint32_t, CanUse_DesGardius, (Effect *effect)) {
    return CALL(Deck_CountKind, effect->player, KIND_THE_MASK_OF_REMNANTS) != 0;
}

/* Whether Michizure can be used: it only answers certain effects, and the card it finds must be a monster. */
GAME_FN(0x582270, CDECLCALL, uint32_t, CanUse_Michizure, (Effect *effect)) {
    uint32_t value = ((uint32_t)FIELD(uint16_t, effect, 0x12) << 16) | (uint32_t)FIELD(uint16_t, effect, 0x10);
    uint32_t kind = effect->index;

    if (kind != KIND_SUMMONED_SKULL && kind != KIND_GEM_KNIGHT_GARNET)
        return 0;
    if ((value & 0x1e00) > 0x800)
        return 0;
    if (value & 0x400000)
        return 0;
    if ((value & 0x3c0000) != 0x380000)
        return 0;

    uint32_t location = CALL(Card_FindLocation, value & 0xff);
    Card card = *(Card *)CALL(Card_At, location & 0xff, (location >> 8) & 0xff, location >> 16);

    if (card.owner != effect->player)
        return 0;
    return CALL(Card_IsMonster, card.id) != 0;
}

/* only while the other player has 3000 life points or less */
GAME_FN(0x582330, CDECLCALL, uint32_t, CanUse_MinorGoblinOfficial, (Effect *effect)) {
    return PLAYER_OF(1 - effect->player)->life <= 3000;
}

/* Gamble: the other player must hold at least six cards, and this side's hand and deck five between them */
GAME_FN(0x582370, CDECLCALL, uint32_t, CanUse_Gamble, (Effect *effect, Effect *cause, uint32_t flag)) {
    if (flag != 0)
        return 0;

    uint32_t player = FIELD(uint8_t, effect, 2) & 1u;
    uint32_t other = (0xffffffffu - player) & 1u;

    if (*(uint8_t *)(ADDR(Player_HandCount) + other * 0xd44u) < 6u)
        return 0;

    uint32_t word = *(uint16_t *)(ADDR(Player_HandCount) + player * 0xd44u);
    uint32_t hand_count = word & 0xffu;
    if (hand_count > 2u)
        return 0;

    uint32_t deck_count = word >> 8;
    return (int32_t)deck_count >= (int32_t)(5u - hand_count);
}

/* only in main phase 1, and only if this player hasn't done anything yet this turn */
GAME_FN(0x582400, CDECLCALL, uint32_t, CanUse_ColdWave, (Effect *effect)) {
    if (DUEL.phase.phase != PHASE_MAIN1)
        return 0;

    Place *self = PLACE_OF(effect->player, PLACE_ITSELF);
    return (~self->state >> PLAYER_FLAG_HAS_ACTED) & 1;
}

GAME_FN(0x582440, CDECLCALL, uint32_t, CanUse_MonsterRecovery, (uint8_t *param)) {
    uint32_t side = param[2] & 1;
    if (CALL(Field_CountMonsters, side) == 0) {
        return 0;
    }

    uint32_t i = 0;
    side = param[2] & 1;

    if (*(uint8_t *)(ADDR(Player_HandCount) + side * 0xd44) != 0) {
        do {
            uint32_t entry = *(uint32_t *)(ADDR(Player_Hand) + (i + side * 0x351) * 4);
            uint32_t entry_field = ((entry >> 12) & 1) + (((entry >> 24) & 0x7f) << 1);
            uint32_t param_field = (((uint32_t)*(uint16_t *)(param + 4)) >> 5) & 0xff;

            if (entry_field != param_field) {
                side = param[2] & 1;
                uint32_t slot_ptr = CALL(Card_At, side, 0xb, i);
                uint32_t slot = *(uint32_t *)(uintptr_t)slot_ptr;
                if (((slot >> 12) & 1) != side) {
                    return 0;
                }
            }

            i++;
        } while ((int32_t)i < (int32_t)(uint32_t)*(uint8_t *)(ADDR(Player_HandCount) + side * 0xd44));
    }

    return 1;
}

/* whether an effect may switch its target to the card lying in this place */
GAME_FN(0x582520, CDECLCALL, uint32_t, Effect_CanRetarget, (Effect *effect, uint32_t player, uint32_t place)) {
    if (!effect || !PLACE_OF(player, place)->card.id) return 0;
    if (CALL(Effect_GetTarget, effect, 0) == TABLE_SPOT(player & 0xff, place & 0xff)) return 0;
    return CALL(Effect_IsTarget, effect, player, place);
}

/* Whether the trap Shift can be used to turn an attack on another monster */
GAME_FN(0x582590, CDECLCALL, uint32_t, CanUse_Shift, (uint32_t effect, uint32_t cause)) {
    if (cause != 0) {
        if (CALL(Effect_TargetsMonster, cause) != 0) {
            uint16_t from = *(const uint16_t *)(cause + 2);
            uint16_t shift_player = (uint16_t)(*(const uint8_t *)(effect + 2) & 1);
            uint16_t attacker = (uint16_t)(((from >> 14) & 1) ^ (from & 1));
            if (attacker != shift_player) {
                uint32_t cause_kind = *(const uint16_t *)cause;
                if (CALL(Card_IsMonster, cause_kind) == 0) {
                    uint32_t target = CALL(Effect_GetTarget, cause, 0);
                    uint8_t shift_player = (uint8_t)(*(const uint8_t *)(effect + 2) & 1);
                    if ((uint8_t)target == shift_player) {
                        uint32_t spot = CALL(Effect_GetTarget, cause, 0);
                        uint8_t target_place = (uint8_t)((spot >> 8) & 0xff);
                        if (target_place <= 4) {
                            for (int32_t place = 0; place < 5; place++) {
                                uint32_t player = *(const uint8_t *)(effect + 2) & 1u;
                                if (CALL(Place_CanBeTargeted, player, (uint32_t)place) != 0) {
                                    player = *(const uint8_t *)(effect + 2) & 1u;
                                    if (CALL(Effect_CanRetarget, cause, player, (uint32_t)place) != 0) {
                                        return 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    uint16_t from = *(const uint16_t *)(effect + 2);
    if ((from & 0xfc0) == 0x480) {
        uint16_t player = (uint16_t)(from & 1);
        uint16_t value_byte0 = *(const uint8_t *)(effect + 0x10);
        if (value_byte0 != player) {
            uint16_t value_byte2 = *(const uint8_t *)(effect + 0x12);
            if (value_byte2 == player) {
                return 1;
            }
        }
    }
    return 0;
}

/* Mask of Restrict must not be on the table, and the player must be able to special summon */
GAME_FN(0x582680, CDECLCALL, uint32_t, CanUse_TributeToSummon, (Effect *effect)) {
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0)
        return 0;
    return CALL(Player_CanSpecialSummon, effect->player) != 0;
}

GAME_FN(0x5826b0, CDECLCALL, int32_t, CanUse_GroundCollapse, (void)) {
    int32_t free_zones = CALL(Field_CountFreeZones, 1);
    free_zones += CALL(Field_CountFreeZones, 0);
    return free_zones > 1;
}

/* Needs a spell card in hand to send to the graveyard */
GAME_FN(0x5826d0, CDECLCALL, uint32_t, CanUse_TypeZeroMagicCrusher, (uint8_t *card, uint32_t unused, uint32_t flag))
{
    if (flag)
        return 0;
    for (int32_t i = 0; i < PLAYER_OF(card[2] & 1)->hand_count; i++)
        if ((uint16_t)CALL(Card_Type, GAME_VAR(uint16_t, ADDR(Player_Hand) + (card[2] & 1) * 0xd44 + i * 4) & 0xfff) == TYPE_SPELL)
            return 2;
    return (FIELD(uint16_t, card, 2) & 0x3000) != 0x1000;
}

/* Targets a face-down defense monster on the other player's side */
GAME_FN(0x582790, CDECLCALL, uint32_t, CanUse_ShadowOfEyes, (Effect *effect, uint32_t unused, uint32_t flag)) {
    if (flag)
        return 0;
    if (effect->index != 7 && effect->index != 8)
        return 0;

    uint32_t target = effect->value;
    uint32_t side = (target >> 8) & 1;
    uint32_t place = (target >> 9) & 0xf;
    if (!(target & 0x2000))
        return 0;
    if (target & 0x4000)
        return 0;
    if (side == effect->player)
        return 0;

    Place *spot = PLACE_OF(side, place);
    if (!spot->card.id)
        return 0;
    if (!spot->defense)
        return 0;
    if (spot->face_up)
        return 0;
    return CALL(Place_CanBeTargeted, side, place) != 0 ? 2 : 0;
}

GAME_FN(0x582860, CDECLCALL, uint32_t, CanUse_IfListed, (Effect *effect)) {
    uint32_t kind = CALL(Card_Kind, effect->id, 0);
    return CALL(Selection_Build, effect->player, kind, 0) != 0;
}

/* The Brain Crusher marked on its player may be special summoned back out of the graveyard; as a toon it also needs Toon World */
GAME_FN(0x582890, CDECLCALL, uint32_t, CanUse_BrainCrusher, (Effect *effect)) {
    uint32_t player;
    uint32_t card;
    uint32_t found;
    int32_t index;

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    index = (int32_t)CALL(Player_FindMark, player, KIND_BRAIN_CRUSHER);

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    if (CALL(Player_CanSpecialSummon, player) == 0) {
        return 0;
    }

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    if (CALL(Field_CountFreeZones, player) == 0) {
        return 0;
    }

    if (index < 0) {
        return 0;
    }

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    found = CALL(Card_FindLocation,
                 (uint32_t)*(volatile uint8_t *)(uintptr_t)(
                     ADDR(Player_MarkValue) + (uint32_t)index * 2u + player * 0xd44u));

    {
        uint32_t spotPlayer = found & 0xffu;
        uint32_t spotPlace = (found >> 8) & 0xffu;
        uint32_t spotSerial = found >> 16;

        card = CALL(Card_At, spotPlayer, spotPlace, spotSerial);

        if (spotPlace != PLACE_GRAVE) {
            return 0;
        }
    }

    {
        uint32_t cardId = (uint32_t)*(volatile uint16_t *)(uintptr_t)card & 0xfffu;

        if (CALL(Card_IsMonster, cardId) == 0) {
            return 0;
        }
    }

    if (CALL(Card_CanBeRevived, card) == 0) {
        return 0;
    }

    {
        uint32_t cardId = (uint32_t)*(volatile uint16_t *)(uintptr_t)card & 0xfffu;

        if (CALL(Card_IsToon, cardId) == 0) {
            return 1;
        }
    }

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    if (CALL(Player_HasToonWorld, player) == 0) {
        return 0;
    }

    return 1;
}

GAME_FN(0x582990, CDECLCALL, uint32_t, CanUse_RevivalJam, (Effect *effect)) {
    uint16_t from = effect->from;
    if ((from & 0xfc0) != 0x540) return 0;
    return PLAYER_OF(from)->life > 1000;
}

GAME_FN(0x5829d0, CDECLCALL, uint32_t, CanUse_ChosenOne, (uint8_t *self, uint32_t unused, uint32_t flag)) {
    uint32_t slot;
    uint32_t count;
    uint32_t i;
    int32_t missing = 0; /* ebp */
    uint32_t present = 0; /* [esp+0x10] local */

    slot = self[2] & 1;
    if (CALL(Field_CountFreeZones, slot) == 0) return 0;

    slot = self[2] & 1;
    if (CALL(Player_CanSpecialSummon, slot) == 0) return 0;

    slot = self[2] & 1;
    count = *(uint8_t *)(ADDR(Player_HandCount) + slot * 0xd44u);
    if (count != 0) {
        i = 0;
        do {
            uint32_t val = *(uint16_t *)(ADDR(Player_Hand) + i * 4u + slot * 0xd44u) & 0xfff;
            if (CALL(Card_IsMonster, val) == 0) {
                missing++;
            } else {
                uint32_t s = self[2] & 1;
                if (CALL(Player_CanSummonSpecially, s, val) != 0) {
                    present++;
                }
            }
            i++;
            slot = self[2] & 1;
            count = *(uint8_t *)(ADDR(Player_HandCount) + slot * 0xd44u);
        } while ((int32_t)i < (int32_t)count);
    }

    if (flag != 0 && missing != 0) missing--;
    if (present == 0) return 0;
    return (missing >= 2) ? 1u : 0u;
}

/* The attacker must be a face up Right or Left Arm of the Forbidden One */
GAME_FN(0x582ae0, CDECLCALL, uint32_t, CanUse_MaskOfWeakness, (Effect *effect)) {
    uint32_t kind = effect->index;
    if (kind != KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE && kind != KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE) return 0;

    uint32_t attacker = BATTLE.attacker;
    uint32_t place_index = BATTLE.attacker_place;
    Place *place = PLACE_OF(attacker, place_index);
    if (place->card.id == 0) return 0;
    if (!place->face_up) return 0;
    return CALL(Place_CanBeTargeted, attacker, place_index) != 0;
}

GAME_FN(0x582b60, CDECLCALL, uint32_t, CanUse_MonsterReincarnation, (Effect *effect, uint32_t unused, uint32_t flag)) {
    if (DUEL.phase.phase == PHASE_END) {
        uint32_t kind = CALL(Card_Kind, effect->id);
        return CALL(Selection_Build, effect->player, kind, 0) != 0;
    }

    if ((int32_t)CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) > 0) return 0;

    uint32_t target = flag != 0 ? effect->id : 0;
    return CALL(Hand_HasEnough, effect->player, 1, target, 1, 0) != 0;
}

GAME_FN(0x582be0, CDECLCALL, uint32_t, CanUse_TornadoWall, (void)) {
    return CALL(Terrain_Is, 0x14d);
}

GAME_FN(0x582bf0, CDECLCALL, uint32_t, CanUse_FairyBox, (Effect *effect)) {
    if (effect->part != 1) {
        return 1;
    }
    if ((effect->from & 0xfc0) != 0x480) {
        return 0;
    }
    return FIELD(uint8_t, effect, 0x10) != effect->player;
}

GAME_FN(0x582c40, CDECLCALL, uint32_t, CanUse_TorrentialTribute, (Effect *effect, uint32_t unused, int32_t trigger)) {
    if (trigger == 0 && effect->index >= 5 && effect->index <= 7) {
        return 1;
    }
    return 0;
}

/* Jam Defender: moves an attack onto a Revival Jam of the defending player */
GAME_FN(0x582c70, CDECLCALL, int32_t, CanUse_JamDefender, (Effect *effect, Effect *cause, int32_t flag)) {
    if (flag != 0) return 0;
    if (cause != NULL && cause->id == effect->id) return 0;
    if ((effect->from & 0xfc0) != 0x480) return 0;

    uint32_t effect_player = effect->from & 1;
    uint32_t attack_player = FIELD(uint8_t, effect, 0x10);
    uint32_t defend_player = FIELD(uint8_t, effect, 0x12);
    uint32_t defend_zone = FIELD(uint8_t, effect, 0x13);
    if (attack_player != 1 - effect_player) return 0;
    if (defend_player != effect_player) return 0;
    if (defend_zone > 4) return 0;

    if (PLACE_OF(defend_player, defend_zone)->card.id == 0) return 0;
    return (int32_t)CALL(Field_CountActiveExcept, defend_player, KIND_REVIVAL_JAM, defend_zone) > 0;
}

GAME_FN(0x582d30, CDECLCALL, uint32_t, CanUse_CardOfSafeReturn, (Effect *effect)) {
    if (effect->part == 1) {
        uint32_t player = effect->player ^ effect->by_other;
        if (PLAYER_OF(player)->deck_count == 0)
            return 0;
    }
    return 1;
}

/* apparently validates a card/selection descriptor against current game state */
typedef struct Pair16 Pair16;

struct Pair16 {
    uint16_t w0; /* 0x00 */
    uint16_t w1; /* 0x02 */
};
_Static_assert(offsetof(Pair16, w0) == 0 && offsetof(Pair16, w1) == 2, "Pair16");

GAME_FN(0x582d80, CDECLCALL, uint32_t, CanUse_LadyPanther, (const Pair16 *param_1, int32_t param_2)) {
    uint16_t w1 = param_1->w1;

    if ((w1 & 0x3000u) == 0x2000u) {
        if (param_2 != 0) {
            return 0;
        }
        if ((((uint8_t)w1 ^ Duel_Phase) & 1u) != 0) {
            return 0;
        }
        if ((GAME_VAR(uint8_t, ADDR(Duel_Flags)) & 1u) != 0) {
            return 0;
        }

        uint32_t id1 = CALL(Card_Kind, (uint32_t)param_1->w0);
        uint32_t bit1 = (uint32_t)(param_1->w1 & 1u);
        uint32_t r1 = CALL(Player_HasMark, bit1, id1);
        if (r1 == 0) {
            return 0;
        }

        uint32_t id2 = CALL(Card_Kind, (uint32_t)param_1->w0);
        uint32_t bit2 = (uint32_t)(param_1->w1 & 1u);
        uint32_t r2 = CALL(Selection_Build, bit2, id2, 0u);
        if (r2 == 0) {
            return 0;
        }
    } else {
        uint32_t v = (uint32_t)w1;
        uint32_t a = ((v >> 14) & 1u) ^ (v & 1u);
        uint32_t b = v & 1u;
        uint32_t c = (v >> 1) & 0x1fu;
        uint32_t r = CALL(Place_CanTribute, a, b, c);
        if (r == 0) {
            return 0;
        }
    }
    return 1;
}

GAME_FN(0x582e40, CDECLCALL, uint32_t, CanUse_ByTributingTwo, (Effect *effect)) {
    return (int32_t)CALL(Field_CountTributes, effect->player, 0xffffffff) > 1;
}

GAME_FN(0x582e60, CDECLCALL, uint32_t, CanUse_LadyAssailant, (uint8_t *card))
{
    return (GAME_VAR(uint16_t, ADDR(Player_HandCount) + (card[2] & 1) * 0xd44) & 0xff00) >= 0x300;
}

GAME_FN(0x582ea0, CDECLCALL, uint32_t, CanUse_FireSorcerer, (Effect *effect)) {
    return PLAYER_OF(effect->player)->hand_count >= 2;
}

GAME_FN(0x582ed0, CDECLCALL, uint32_t, CanUse_VanitysFiend, (Effect *effect, uint32_t unused, uint32_t trigger)) {
    if (trigger != 0) {
        return 0;
    }
    if (PLAYER_OF(effect->player)->hand_count == 0) {
        return 0;
    }
    return (int32_t)CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) <= 0;
}

/* The Summoner tributes itself, so its own place doesn't count toward the tribute */
GAME_FN(0x582f20, CDECLCALL, uint32_t, CanUse_SummonerOfIllusions, (Effect *effect, uint32_t unused, uint32_t part)) {
    (void)unused;
    if (part != 0) {
        return 0;
    }

    if (CALL(Selection_Build, effect->player, KIND_SUMMONER_OF_ILLUSIONS, 0) == 0) {
        return 0;
    }

    if (CALL(Field_CountTributes, effect->player, TABLE_SPOT(effect->player, effect->place)) == 0) {
        return 0;
    }

    return CALL(Player_CanSpecialSummon, effect->player) != 0;
}

/* Whether the player can use Bazoo to banish cards from the graveyards */
GAME_FN(0x582fa0, CDECLCALL, uint32_t, CanUse_Bazoo, (Effect *effect, uint32_t unused, int32_t arg)) {
    uint32_t word;
    uint32_t side;
    (void)unused;

    if (arg != 0)
        return 0;

    side = effect->player;
    if (CALL(Player_CanBanishGrave, side) == 0)
        return 0;

    word = effect->from;
    side = word & 1;
    if ((*(const uint8_t *)(ADDR(Place_FlagsHigh) + side * 0xd44 + ((word >> 1) & 0x1f) * 0x90) & 2) == 0)
        return 0;

    if (CALL(Player_HasMark, side, KIND_SPIRIT_ELIMINATION) != 0) {
        return (int32_t)CALL(Field_CountMonsters, side) > 1;
    }

    return (int32_t)CALL(Selection_Build, side, CALL(Card_Kind, effect->id, 0), 0) > 0;
}

/* Needs a free spell zone and a copy of itself in the graveyard */
GAME_FN(0x583050, CDECLCALL, uint32_t, CanUse_DarkNecrofear, (Effect *effect)) {
    if (effect->part != 2) {
        return 0;
    }

    if ((int32_t)CALL(Field_FindFreeSpellZone, effect->player) < 0) {
        return 0;
    }

    return (int32_t)CALL(Grave_FindCopy, effect->player, (int32_t)((effect->flags & 0x1fe0) >> 5)) >= 0;
}

GAME_FN(0x5830b0, CDECLCALL, uint32_t, CanUse_Gilasaurus, (Effect *effect)) {
    uint32_t side = 1 - effect->player;
    if (!CALL(Selection_Build, side, CALL(Card_Kind, effect->id), 0))
        return 0;
    if ((int32_t)CALL(Field_CountFreeZones, side) <= 0)
        return 0;
    return CALL(Player_CanSpecialSummon, side) != 0;
}

/* Needs two spells or traps on the field */
GAME_FN(0x583120, CDECLCALL, uint32_t, CanUse_TornadoBird, (void)) {
    int32_t count = (int32_t)CALL(Field_CountSpells, 1, 0, 0, 1) + (int32_t)CALL(Field_CountSpells, 0, 0, 0, 1);
    return count >= 2;
}

/* Needs two cards of kind 0x5f4 to choose from */
GAME_FN(0x583150, CDECLCALL, uint32_t, CanUse_Wroughtweiler, (Effect *effect)) {
    return (int32_t)CALL(Selection_Build, effect->player, 0x5f4, 0) >= 2;
}

/* Works while a continuous or equip spell of either player lies on the table. */
GAME_FN(0x583180, CDECLCALL, int32_t, CanUse_CollectedPower, (uint32_t effect, uint32_t arg, uint32_t targets)) {
    if (targets == 0) {
        for (int32_t player = 0; player < 2; player++) {
            uint32_t spell = ADDR(SpellPlace_Card) + (uint32_t)(player & 1) * 3396;
            for (int32_t place = PLACE_SPELL; place < 10; place++) {
                uint32_t id = *(const uint32_t *)spell & 0xfff;
                if (CALL(Card_IsLasting, (uint32_t)player, (uint32_t)place, (int32_t)id) != 0) {
                    return 1;
                }
                spell += 0x90;
            }
        }
    }
    return 0;
}

/* Only usable against the other player's side of the field */
GAME_FN(0x5831f0, CDECLCALL, uint32_t, CanUse_DarkSpiritOfTheSilent, (Effect *effect)) {
    if (effect->index != 0x12) {
        return 0;
    }

    uint32_t side = (uint8_t)effect->value;
    if (side == effect->player) {
        return 0;
    }
    return CALL(Place_CanBeTargeted, side, (uint8_t)(effect->value >> 8)) != 0;
}

/* Skull Lair can destroy a face up monster whose level the monsters to banish from the graveyard allow */
GAME_FN(0x583240, CDECLCALL, uint32_t, CanUse_SkullLair, (Effect *effect, Effect *cause, uint32_t step)) {
    (void)cause;
    if (step != 0)
        return 0;
    if (CALL(Player_CanBanishGrave, FIELD(uint8_t, effect, 2) & 1)) {
        uint32_t count;
        if (CALL(Player_HasMark, FIELD(uint8_t, effect, 2) & 1, KIND_SPIRIT_ELIMINATION))
            count = CALL(Field_CountMonsters, FIELD(uint8_t, effect, 2) & 1);
        else
            count = CALL(Grave_CountMonsters, FIELD(uint8_t, effect, 2) & 1);
        if (count != 0) {
            for (int player = 0; player < 2; player++) {
                uint8_t *flags = (uint8_t *)&Place_Flags + (player & 1) * 0xd44;
                for (int place = 0; place < 5; place++, flags += 0x90) {
                    uint32_t id = *(uint16_t *)(flags - 6) & 0xfff;
                    if ((*flags & 2) != 0 && id != 0 && (uint16_t)CALL(Card_Level, id) != 0) {
                        uint32_t level = CALL(Card_Level, id) & 0xffff;
                        if ((int32_t)level <= (int32_t)count)
                            return 2;
                    }
                }
            }
        }
    }
    return (effect->from & 0x3000) != 0x1000 ? 3 : 0;
}

/* Needs a monster in a graveyard */
GAME_FN(0x583340, CDECLCALL, uint32_t, CanUse_DealOfPhantom, (Effect *effect, uint32_t target, int32_t part)) {
    if (part != 0)
        return 0;
    return (int32_t)CALL(Grave_CountMonsters, effect->player) > 0;
}

/* Destruction Punch can be used in answer to the turn player's fighter, and only while its low value word is below its high one */
GAME_FN(0x583370, CDECLCALL, uint32_t, CanUse_DestructionPunch, (Effect *effect, Effect *cause, uint32_t step)) {
    (void)cause;
    if (step == 0 && effect->index == 13) {
        uint32_t turn_player = DUEL.phase.player;
        if (effect->player != turn_player) {
            uint8_t *fighter_flags = &Fighter1_Flags - turn_player * 0x10;
            if ((*fighter_flags & 0x20) && FIELD(uint16_t, effect, 0x10) < FIELD(uint16_t, effect, 0x12))
                return 1;
        }
    }
    return 0;
}

GAME_FN(0x5833d0, CDECLCALL, uint32_t, CanUse_FusionGate, (Effect *effect, uint32_t arg, uint32_t targets)) {
    if (effect->part != 1)
        return 1;
    return CALL(CanUse_Polymerization, effect, arg, targets);
}

/* Five monsters must be pickable from the graveyards, and no Dark Magician of Chaos may be active */
GAME_FN(0x583400, CDECLCALL, uint32_t, CanUse_BurialFromDifferentDimension, (Effect *effect)) {
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) > 0)
        return 0;
    return (int32_t)CALL(Selection_Build, effect->player, KIND_BURIAL_FROM_A_DIFFERENT_DIMENSION, 0) >= 5;
}
