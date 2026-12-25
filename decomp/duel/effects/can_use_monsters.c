/* When monsters' effects can be used */
#include "../../types/battle.h"
#include "../../types/chain.h"

/* Time Wizard needs a monster of the other player on the table */
GAME_FN(0x57f240, CDECLCALL, uint32_t, CanUse_TimeWizard, (Effect *effect, uint32_t cause, uint32_t part))
{
    if (part != 0 || !PLACE_OF(effect->player, effect->place)->ready) return 0;

    for (uint32_t place = 0; place < 5; place++) {
        if (PLACE_OF(1 - effect->player, place)->card.id != 0) return 1;
    }
    return 0;
}

/* Kuriboh is discarded from the hand on the other player's turn */
GAME_FN(0x57f2c0, CDECLCALL, uint32_t, CanUse_Kuriboh, (Effect *effect)) {
    uint16_t from = effect->from;
    uint8_t phase = Duel_Phase;
    if (((from ^ phase) & 1) == 0)
        return 0;
    return (from & 0xfc0u) == 0x340u;
}

/* the cocoon goes to the spell zone, and its summon needs a free monster zone */
GAME_FN(0x57f2f0, CDECLCALL, uint32_t, CanUse_CocoonOfEvolution, (Effect *effect, uint32_t cause, int32_t part))
{
    uint32_t slot;
    uint32_t id;
    (void)cause;

    if (part == 0) return 0;

    slot = (uint32_t)FIELD(uint8_t, effect, 2) & 1;
    if ((GAME_VAR(uint32_t, ADDR(Player_State) + slot * 0xd44) & 0x20000) != 0) return 0;

    if (CALL(Field_CountFreeZones, slot) == 0) return 0;

    slot = (uint32_t)FIELD(uint8_t, effect, 2) & 1;
    id = effect->id;
    return (CALL(Field_HasRoomForSpell, slot, id) != 0) ? 1u : 0u;
}

/* Red-Eyes B. Dragon and Zoa with Metalmorph on them */
GAME_FN(0x57f360, CDECLCALL, uint32_t, CanUse_TurnToMetal, (volatile uint16_t *effect, uint32_t unused, uint32_t cause)) {
    (void)unused;

    /* Effect.from: player, place, part and by_other in one word */
    uint32_t from = effect[1];
    uint32_t player = from & 1;
    uint32_t target = ((from >> 14) & 1) ^ player;

    if (cause != 0) return 0;
    if ((from & 0x3000) == 0x2000) return 0;

    uint32_t place = (from >> 1) & 0x1f;
    if (!CALL(Place_CanTribute, target, player, place)) return 0;
    if (!CALL(Player_CanSpecialSummon, target)) return 0;

    from = effect[1];
    player = from & 1;
    place = (from >> 1) & 0x1f;
    if (!CALL(Place_CountLinkedKind, player, place, KIND_METALMORPH)) return 0;

    uint32_t kind = CALL(Card_Kind, effect[0]) & 0xffff;
    uint32_t metal_kind = 0;
    if (kind == KIND_RED_EYES_B_DRAGON) metal_kind = KIND_RED_EYES_BLACK_METAL_DRAGON;
    else if (kind == KIND_ZOA) metal_kind = KIND_METALZOA;

    uint32_t metal_id = CALL(Card_FromKind, metal_kind) & 0xffff;
    if (CALL(Card_IsProhibited, metal_id, 0xffffffff) != 0) return 0;
    if (!CALL(Deck_CountKind, target, metal_kind)) return 0;
    if (CALL(Field_CountFreeZones, target) != 0) return 1;

    from = effect[1];
    player = from & 1;
    if (player != target) return 0;

    place = (from >> 1) & 0x1f;
    return CALL(Zone_IsUsable, player, place) != 0;
}

GAME_FN(0x57f490, CDECLCALL, uint32_t, CanUse_ByTributing, (Effect *effect, uint32_t unused, Effect *cause)) {
    if (cause) return 0;
    return (int32_t)CALL(Field_CountTributes, effect->player, 0xffffffff) > 0;
}

/* needs a tribute, but not from the card's own spot */
GAME_FN(0x57f4c0, CDECLCALL, uint32_t, CanUse_ByTributingAnother, (Effect *effect, uint32_t unused, Effect *cause)) {
    if (cause) return 0;
    uint32_t player = effect->player;
    uint32_t spot = TABLE_SPOT(player, effect->place);
    return (int32_t)CALL(Field_CountTributes, player, spot) > 0;
}

GAME_FN(0x57f510, CDECLCALL, uint32_t, CanUse_AxeOfDespair, (Effect *effect)) {
    if (effect->part == 2) return CALL(Field_CountTributes, effect->player, 0xffffffff) ? 2 : 0;
    return 1;
}

GAME_FN(0x57f550, CDECLCALL, int32_t, CanUse_EquipOrWhenLeft, (Effect *effect)) {
    return effect->part == 2 ? 2 : 1;
}

GAME_FN(0x57f570, CDECLCALL, uint32_t, CanUse_PayForDeckTop, (Effect *effect)) {
    if (effect->part != 2) return 1;
    return (uint32_t)PLAYER_OF(effect->player)->life > 500 ? 2 : 0;
}

GAME_FN(0x57f5c0, CDECLCALL, uint32_t, CanUse_WhileFaceUp, (Effect *effect, uint32_t unused, Effect *cause)) {
    if (cause) return 0;
    return PLACE_OF(effect->player, effect->place)->face_up;
}

/* the effect can be used when the chosen player still has cards in the deck (the deck count is the
 * high byte of the word this reads, so the compare is on the whole word) */
GAME_FN(0x57f610, CDECLCALL, uint32_t, CanUse_BigEye, (Effect *effect)) {
    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    uint16_t counts = ((uint16_t *)ADDR(Player_HandCount))[player * 0x6a2];
    return (counts & 0xff00) != 0;
}

GAME_FN(0x57f640, CDECLCALL, int32_t, CanUse_ElegantEgotist, (Effect *effect)) {
    if (!CALL(Player_CanSpecialSummon, effect->player)) return 0;
    if (!CALL(Field_CountFreeZones, effect->player)) return 0;
    uint32_t harpies = CALL(Field_CountFaceUpBoth, KIND_CYBER_HARPIE_LADY);
    harpies += CALL(Field_CountFaceUpBoth, KIND_HARPIE_LADY);
    return harpies != 0;
}

/* can be used when the other player has a face-down monster */
GAME_FN(0x57f6a0, CDECLCALL, uint32_t, CanUse_DarkPiercingLight, (Effect *effect)) {
    Place *place = &PLAYER_OF(effect->player ^ 1)->places[PLACE_MONSTER];
    for (uint32_t i = 0; i < 5; i++, place++) {
        if (place->card.id != 0 && !place->face_up) return 1;
    }
    return 0;
}

/* only while the opponent's attack is aimed at this very monster */
GAME_FN(0x57f6f0, CDECLCALL, uint32_t, CanUse_LegendaryKnight, (Effect *effect)) {
    if (effect->index != 0xd) {
        return 0;
    }

    uint32_t player = effect->player;
    uint32_t place = effect->place;

    if (!PLACE_OF(player, place)->ready) {
        return 0;
    }

    if (BATTLE.attacker != 1 - player || BATTLE.defender != player) {
        return 0;
    }
    if (BATTLE.target_place != place) {
        return 0;
    }

    return CALL(Place_CanBeTargeted, BATTLE.attacker, BATTLE.attacker_place) != 0;
}

/* needs 1000 life points and someone to pick from a list */
GAME_FN(0x57f7b0, CDECLCALL, uint32_t, CanUse_MonsterEye, (Effect *effect)) {
    uint32_t player = effect->player;

    if (PLAYER_OF(player)->life < 1000) {
        return 0;
    }

    uint32_t kind = CALL(Card_Kind, effect->id);
    return (int32_t)CALL(Selection_Build, player, kind, 0) > 0;
}

/* in the main phase, a face up card that can be tributed and two monsters to destroy */
GAME_FN(0x57f810, CDECLCALL, uint32_t, CanUse_BlastJuggler,
        (Effect *effect, Effect *cause, uint32_t part)) {
    uint32_t count = 0;

    if (part != 0) return 0;

    uint8_t phase = Duel_Phase;
    uint16_t from = effect->from;
    if (((from ^ phase) & 1) != 0) return 0;    /* its owner must be the player whose turn it is */
    if ((phase & 0xe) != PHASE_MAIN1) return 0;

    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;
    if ((*(uint8_t *)(ADDR(Place_Flags) + player * 0xd44u + place * 0x90u) & 2) == 0) return 0;

    if (CALL(Place_CanTribute, player, player, place) == 0) return 0;

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
    *slot = 0;
    for (;;) {
        uint32_t target_player = *slot & 0xff;
        for (uint32_t target_place = 0; target_place < 5; target_place++) {
            uint32_t target = ((target_place & 0xff) << 8) | target_player;
            if (CALL(Target_BlastJuggler, effect, target) != 0) {
                count++;
                if (count > 1) return 1;
            }
        }
        uint32_t next = *slot + 1;
        *slot = next;
        if ((int32_t)next >= 2) return 0;
    }
}

/* Cyber Stein: costs 5000 life points, needs a card in the fusion pile and a free monster zone */
GAME_FN(0x57f8d0, CDECLCALL, int32_t, CanUse_CyberStein, (Effect *effect)) {
    uint32_t player = effect->player;

    if (PLAYER_OF(player)->life <= 5000) {
        return 0;
    }
    if (PLAYER_OF(player)->fusion_count == 0) {
        return 0;
    }
    if (CALL(Player_CanSpecialSummon, player) == 0) {
        return 0;
    }

    return CALL(Field_CountFreeZones, effect->player) != 0;
}

/* a card in the hand is always available, whatever is asked */
GAME_FN(0x57f930, CDECLCALL, uint32_t, CanUse_FromHand, (Effect *effect, Effect *cause, uint32_t part)) {
    (void)effect;
    (void)cause;
    return part != 0;
}

/* only with more than 2000 life points */
GAME_FN(0x57f940, CDECLCALL, uint32_t, CanUse_NeedleBall, (Effect *effect)) {
    return PLAYER_OF(effect->player)->life > 2000;
}

/* asks whether Gale Dogra can be used: it costs 3000 life points and a monster in the fusion pile */
GAME_FN(0x57f970, CDECLCALL, uint32_t, CanUse_GaleDogra, (Effect *effect)) {
    uint32_t offset = (FIELD(uint8_t, effect, 2) & 1) * 0xd44u;

    uint16_t life = *(uint16_t *)((uint8_t *)&GAME_VAR(uint8_t, ADDR(Player_LifePoints)) + offset);
    if (life <= 0xbb8)
        return 0;

    /* the word holds the pile counts, the high byte is the fusion pile's */
    uint16_t pile_counts = *(uint16_t *)((uint8_t *)&GAME_VAR(uint8_t, ADDR(Player_LifePoints)) + offset + 6);
    return (pile_counts & 0xff00u) != 0;
}

/* costs 500 life points and a free monster zone on the other side */
GAME_FN(0x57f9b0, CDECLCALL, uint32_t, CanUse_SkullArchfiend, (Effect *effect)) {
    uint32_t player = effect->player;

    if (PLAYER_OF(player)->life <= 500) {
        return 0;
    }
    return CALL(Field_CountFreeZones, 1 - player) != 0;
}

/* Can be used by the player whose turn it is, in main phase 1, on a face-up card whose effect is ready */
GAME_FN(0x57f9f0, CDECLCALL, uint32_t, CanUse_Milla,
        (Effect *effect, uint32_t cause, uint32_t part)) {
    (void)cause;

    if (part != 0)
        return 0;

    uint8_t phase = Duel_Phase;
    uint16_t from = effect->from;

    if ((((uint8_t)from ^ phase) & 0x01) != 0)
        return 0;
    if ((phase & 0x0e) != PHASE_MAIN1)
        return 0;

    uint32_t offset = ((uint32_t)from & 0x01) * 0x0d44
                    + (((uint32_t)from >> 1) & 0x1f) * 0x0090;
    uint16_t flags = *(uint16_t *)((uint8_t *)&Place_Flags + offset);

    if ((flags & 0x02) == 0)
        return 0;
    return ((uint32_t)flags >> 9) & 0x01;
}

/* Can be used while the other player has the right face-up spell on the table */
GAME_FN(0x57fa60, CDECLCALL, uint32_t, CanUse_WeatherReport, (Effect *effect)) {
    int32_t found = (int32_t)CALL(Field_FindFaceUpSpell, 1 - effect->player, 0x15b);
    return found >= 0 ? 1u : 0u;
}

/* Can be used when there are at least two spells or traps on the table */
GAME_FN(0x57fa90, CDECLCALL, uint32_t, CanUse_TigerDragon, (void)) {
    int32_t player1_spells = (int32_t)CALL(Field_CountSpells, 1, 0, 1, 1);
    int32_t player0_spells = (int32_t)CALL(Field_CountSpells, 0, 0, 1, 1);
    return (int32_t)((uint32_t)player1_spells + (uint32_t)player0_spells) >= 2 ? 1u : 0u;
}

/* Not during the battle phase */
GAME_FN(0x57fac0, CDECLCALL, uint32_t, CanUse_MutantMindmaster, (void)) {
    return DUEL.phase.phase != PHASE_BATTLE ? 1u : 0u;
}

GAME_FN(0x57fae0, CDECLCALL, uint32_t, CanUse_KunaiWithChain,
        (Effect *effect, uint32_t cause, uint32_t part)) {
    if (part != 0)
        return 0;
    if (effect->index != 0x12)
        return 1;

    uint32_t player = effect->value & 0xff;
    uint32_t place = effect->value >> 8 & 0xff;
    Place *target = PLACE_OF(player, place);

    if (target->card.id == 0)
        return 1;
    if (target->defense)
        return 1;
    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 1;
    return effect->player != player ? 2 : 1;
}

/* Only the card's lasting effect can bring out the next level from the deck */
GAME_FN(0x57fb70, CDECLCALL, uint32_t, CanUse_LevelUp, (Effect *effect)) {
    if (effect->part != 1)
        return 1;

    uint32_t player = effect->by_other ^ effect->player;
    uint32_t spot = CALL(Place_AttachedTo, effect->player, effect->place);
    if ((uint16_t)spot == 0xffff)
        return 0;

    uint32_t host = spot & 0xff;
    uint32_t host_place = spot >> 8 & 0xff;

    if (CALL(Place_CanTribute, player, host, host_place) == 0)
        return 0;

    if (CALL(Field_CountFreeZones, player) == 0) {
        if (host != player)
            return 0;
        if (CALL(Zone_IsUsable, host, host_place) == 0)
            return 0;
    }

    if (CALL(Player_CanSpecialSummon, player) == 0)
        return 0;

    return CALL(Deck_CountKind, player, 0x170) != 0 ? 2 : 0;
}

GAME_FN(0x57fc40, CDECLCALL, uint32_t, CanUse_HarpiesFeatherDuster, (const uint8_t *param)) {
    uint32_t player = 1u - (param[2] & 1u);
    int32_t result = (int32_t)CALL(Field_CountSpells, player, 0, 0, 1);
    return result > 0 ? 1u : 0u;
}

/* the card lying in a place on the table, 0 when the place is empty */
#define CARD_AT(player, place) (GAME_VAR(uint16_t, ADDR(Place_Card) + (place) * sizeof(Place) + (player) * sizeof(Player)) & 0xfffu)

/* These cards need a face-down trap to work on. Bait Doll also asks whether a card that is no trap could be used */
GAME_FN(0x57fc70, CDECLCALL, uint32_t, CanUse_FakeTrap, (uint8_t *asking, uint8_t *answered, uint32_t part))
{
    Effect *effect = (Effect *)asking;
    Effect *cause = (Effect *)answered;

    if (part != 0 || cause == 0)
        return 0;

    uint16_t cause_from = cause->from;
    if ((((cause_from >> 14) & 1u) ^ (cause_from & 1u)) == (FIELD(uint8_t, effect, 2) & 1u))
        return 0;

    switch (CALL(Card_Kind, cause->id) & 0xffff) {
    case KIND_TOY_MAGICIAN:
    case KIND_TRAP_MASTER:
    case KIND_REMOVE_TRAP:
    case KIND_MYSTICAL_SPACE_TYPHOON:
    case KIND_GUST:
    case KIND_DRIVING_SNOW: {
        uint32_t target = CALL(Effect_GetTarget, cause, 0);
        uint32_t player = target & 0xff;
        uint32_t place = (target >> 8) & 0xff;
        uint32_t card = CARD_AT(player & 1, place);
        if (card == 0)
            return 0;
        uint16_t from = effect->from;
        if (player == (from & 1u) && place == ((from >> 1) & 0x1fu))
            return 0;
        return (uint16_t)CALL(Card_Type, card) == TYPE_TRAP;
    }

    case KIND_HARPIES_FEATHER_DUSTER:
    case KIND_HEAVY_STORM:
    case KIND_GRYPHON_WING:
    case KIND_FINAL_DESTINY:
        for (uint32_t place = PLACE_SPELL; place < PLACE_FIELD; ++place) {
            uint16_t from = effect->from;
            uint32_t card = CARD_AT(from & 1u, place);
            if (card != 0 && place != ((from >> 1) & 0x1fu) && (uint16_t)CALL(Card_Type, card) == TYPE_TRAP)
                return 1;
        }
        return 0;

    case KIND_TIGER_DRAGON:
        for (uint32_t i = 0; i < 2; ++i) {
            uint32_t target = CALL(Effect_GetTarget, cause, i);
            uint32_t player = target & 0xff;
            uint32_t place = (target >> 8) & 0xff;
            uint32_t card = CARD_AT(player & 1, place);
            if (card == 0)
                continue;
            uint16_t from = effect->from;
            if (player == (from & 1u) && place == ((from >> 1) & 0x1fu))
                continue;
            if ((uint16_t)CALL(Card_Type, card) == TYPE_TRAP)
                return 1;
        }
        return 0;

    case KIND_BAIT_DOLL: {
        uint32_t target = CALL(Effect_GetTarget, cause, 0);
        uint32_t player = target & 0xff;
        uint32_t place = (target >> 8) & 0xff;
        uint32_t card = CARD_AT(player & 1, place);
        if (card == 0)
            return 0;
        uint16_t from = effect->from;
        if (player == (from & 1u) && place == ((from >> 1) & 0x1fu))
            return 0;
        if ((uint16_t)CALL(Card_Type, card) == TYPE_TRAP)
            return 1;
        CALL(Place_CanUseSet, player, place, card);
        return 0;
    }

    default:
        return 0;
    }
}

/* Whether Relinquished may absorb a monster: it holds none yet, has a free spell zone for itself
 * and its effect is ready */
GAME_FN(0x57ff50, CDECLCALL, uint32_t, CanUse_Relinquished, (Effect *effect, uint32_t cause, uint32_t answer))
{
    uint32_t player = effect->player;
    uint32_t place = effect->place;

    if (answer != 0)
        return 0;
    if ((uint16_t)CALL(Place_FindAbsorbed, player, place) != 0xffff)
        return 0;
    if (CALL(Field_FindFreeSpellZone, player) == 0xffffffff)
        return 0;

    return PLACE_OF(player, place)->ready;
}

GAME_FN(0x57ffd0, CDECLCALL, uint32_t, CanUse_JigenBakudan, (uint8_t *param_1, uint32_t param_2, int32_t param_3)) {
    uint8_t flag;
    uint32_t word;
    uint32_t sel;
    uint32_t idx;
    uint32_t table_index;
    uint8_t *table;

    (void)param_2;

    if (param_3 != 0) {
        return 0;
    }

    flag = Duel_Phase;
    word = *(uint16_t *)(param_1 + 2);

    if ((((uint8_t)word ^ flag) & 1) != 0) {
        return 1;
    }
    if ((flag & 0xe) != 2) {
        return 1;
    }

    sel = word & 1;
    idx = (word >> 1) & 0x1f;
    table_index = sel * 0xd44 + idx * 0x90;
    table = (uint8_t *)&Place_FlagsHigh;

    if ((table[table_index] & 2) != 0) {
        return 0;
    }

    if (CALL(Place_CanTribute, sel, sel, idx) == 0) {
        return 0;
    }
    return 1;
}

GAME_FN(0x580050, CDECLCALL, uint32_t, CanUse_OncePerTurn, (Effect *effect, uint32_t cause, uint32_t part)) {
    Place *place;

    (void)cause;

    if (part != 0)
        return 0;

    place = PLACE_OF(effect->player, effect->place);
    return place->ready;
}

/* Any use but the effect that comes by itself needs a card in its place */
GAME_FN(0x5800a0, CDECLCALL, uint32_t, CanUse_ParasiteParacide, (Effect *effect)) {
    if (effect->part != 2) {
        Place *place = PLACE_OF(effect->player, effect->place);
        if (place->card.id == 0)
            return 0;
    }
    return 1;
}

/* The three Magnet Warriors in the graveyard are tributed for one summon */
GAME_FN(0x580100, CDECLCALL, int32_t, CanUse_Valkyrion, (Effect *effect, uint32_t cause, uint32_t part)) {
    uint32_t player;
    uint32_t side;

    (void)cause;

    if (part != 0)
        return 0;

    player = effect->player;
    side = player ^ effect->by_other;

    if (CALL(Place_CanTribute, side, player, effect->place) == 0)
        return 0;

    if ((int32_t)CALL(Field_CountFreeZones, side) < 2 + (side != effect->player))
        return 0;

    if (CALL(Player_CanSpecialSummon, side) == 0)
        return 0;
    if (CALL(Grave_CountKind, side, KIND_ALPHA_THE_MAGNET_WARRIOR) == 0)
        return 0;
    if (CALL(Grave_CountKind, side, KIND_BETA_THE_MAGNET_WARRIOR) == 0)
        return 0;
    return CALL(Grave_CountKind, side, KIND_GAMMA_THE_MAGNET_WARRIOR) != 0 ? 2 : 0;
}

/* Time Machine: needs exactly one monster just destroyed in battle that can be brought back */
GAME_FN(0x5801c0, CDECLCALL, uint32_t, CanUse_TimeMachine, (Effect *effect, uint32_t cause, uint32_t flag)) {
    (void)cause;
    if (flag != 0)
        return 0;
    uint16_t from = effect->from;
    if ((from & 0xfc0) != 0x540)
        return 0;
    if (!CALL(Player_CanSpecialSummon, (uint32_t)(from & 1)))
        return 0;

    uint32_t state = Trigger_State;
    int32_t count = (int32_t)((state >> 8) & 0x7f);
    int32_t found_count = 0;
    if (count <= 0)
        return 0;
    for (int32_t i = 0; i < count; ++i) {
        if ((&Trigger_Kinds)[i] != TRIGGER_DESTROYED_IN_BATTLE)
            continue;
        uint32_t destroyed = (&Trigger_Places)[i];
        if ((destroyed & 0x8000) != 0 && (destroyed & 0x4000) != 0 && (destroyed & 0x3c0000) == 0x380000)
            ++found_count;
    }
    if (found_count != 1)
        return 0;

    uint32_t value = (uint32_t)FIELD(uint16_t, effect, 0x10) | ((uint32_t)FIELD(uint16_t, effect, 0x12) << 16);
    if ((value & 0x8000) == 0 || (value & 0x4000) == 0 || (value & 0x3c0000) != 0x380000)
        return 0;

    uint32_t location = CALL(Card_FindLocation, value & 0xff);
    if ((int32_t)CALL(Field_FindFreeZone, (value >> 8) & 1) < 0)
        return 0;
    if (((location >> 8) & 0xff) != PLACE_GRAVE)
        return 0;

    uint16_t *card = (uint16_t *)CALL(Card_At, location & 0xff, PLACE_GRAVE, location >> 16);
    if (!CALL(Card_IsMonster, (uint32_t)(*card & 0xfff)))
        return 0;
    if (!CALL(Card_CanBeRevived, card))
        return 0;
    if (CALL(Card_IsToon, (uint32_t)(*card & 0xfff)) && !CALL(Player_HasToonWorld, (uint32_t)(effect->player)))
        return 0;
    return 1;
}
