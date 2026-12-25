/* Which cards are worth playing in the main phase */
#include "../types/duel.h"

/* counts the targets the other player has picked for this effect */
GAME_FN(0x5b4860, CDECLCALL, uint32_t, Cpu_HasOpponentsTarget, (Effect *effect)) {
    return (int32_t)CALL(Effect_CountTargetsOf, effect, effect->player ^ 1) > 0;
}

GAME_FN(0x5b4890, CDECLCALL, int32_t, Cpu_HasNoCopyOut, (uint8_t *param)) {
    uint32_t cardIndex = (uint32_t)(*(volatile uint16_t *)param);
    uint32_t cardId = CALL(Card_Kind, cardIndex);
    uint32_t flag = (uint32_t)(*((volatile uint8_t *)param + 2) & 1);
    uint32_t result = CALL(Field_CountKind, flag, cardId);
    uint8_t flags = *((volatile uint8_t *)param + 2);
    uint32_t threshold = ((uint32_t)(flags & 0x3e) <= 0x14) ? 1u : 0u;
    uint32_t diff = result - threshold;
    return (int32_t)diff <= 0;
}

GAME_FN(0x5b48d0, CDECLCALL, uint32_t, Cpu_WantsLifeChange, (Effect *effect)) {
    return CALL(Cpu_CheckRapidFireMagician, effect->player);
}

GAME_FN(0x5b48f0, CDECLCALL, uint32_t, Cpu_WantsColdWave, (Effect *effect)) {
    return (int32_t)CALL(Cpu_CompareFields, effect->player) > 0;
}

GAME_FN(0x5b4910, CDECLCALL, uint32_t, Cpu_WantsTremendousFire, (Effect *effect)) {
    uint32_t player = effect->player;
    return (int32_t)PLAYER_OF(player ^ 1)->life < (int32_t)PLAYER_OF(player)->life + 500;
}

GAME_FN(0x5b4970, CDECLCALL, uint32_t, Cpu_WantsFeatherDuster, (Effect *effect)) {
    return (int32_t)CALL(Field_CountSpells, effect->player ^ 1, 0, 0, 1) > 1;
}

GAME_FN(0x5b49a0, CDECLCALL, uint32_t, Cpu_WantsSpaceTyphoon, (Effect *effect)) {
    return (int32_t)CALL(Field_CountSpells, effect->player ^ 1, 1, 0, 1) > 0;
}

GAME_FN(0x5b49d0, CDECLCALL, uint32_t, Cpu_WantsGiantTrunade, (uint8_t *p)) {
    volatile uint8_t *vp = (volatile uint8_t *)p;
    int32_t ret;
    uint32_t found;
    uint32_t r;
    uint32_t raw;
    uint32_t id;

    ret = (int32_t)CALL(Field_FindFaceUpSpell, ((uint32_t)vp[2]) & 1u, 0x488u);
    if (ret >= 0)
        return 1;

    if (CALL(Field_CountMonsters, 1u - (((uint32_t)vp[2]) & 1u)) == 0) {
        if (CALL(Field_CountMonsters, ((uint32_t)vp[2]) & 1u) != 0) {
            ret = (int32_t)CALL(Field_CountSpells,
                1u - (((uint32_t)vp[2]) & 1u),
                0u, 0u, 1u);
            if (ret > 0)
                return 1;
        }
    }

    found = CALL(Field_FindFaceUpSpell, ((uint32_t)vp[2]) & 1u, 0x447u);
    if ((int32_t)found >= 0) {
        uint32_t side = ((uint32_t)vp[2]) & 1u;

        r = CALL(Place_FindEquipped, side, found);
        if ((uint16_t)r == 0xffffu)
            return 1;

        {
            uint32_t low = r & 1u;
            uint32_t high = (r >> 8) & 0xffu;
            uintptr_t addr = (uintptr_t)ADDR(Place_Card)
                           + (uintptr_t)(high * 0x90u)
                           + (uintptr_t)(low * 0x351u * 4u);

            raw = *(uint16_t *)addr;
        }

        id = CALL(Card_Kind, raw & 0xfffu);
        id &= 0xffffu;

        if (id == 0x2fu || id == 0x23du)
            return 1;
    }

    return 0;
}

GAME_FN(0x5b4ae0, CDECLCALL, uint32_t, Cpu_WantsHeavyStorm, (Effect *effect)) {
    uint32_t player = effect->player;
    int32_t opponents = (int32_t)CALL(Field_CountSpells, player ^ 1, 0, 0, 1);
    int32_t own = (int32_t)CALL(Field_CountSpells, player, 0, 0, 1);
    return opponents > own;
}

/* worth it when it hits more than one of its own machines */
GAME_FN(0x5b4b30, CDECLCALL, uint32_t, Cpu_WantsLimiterRemoval, (Effect *effect)) {
    return (int32_t)CALL(Effect_CountTargetsOf, effect, effect->player) > 1;
}

GAME_FN(0x5b4b50, CDECLCALL, uint32_t, Cpu_WantsSoulRelease, (Effect *effect)) {
    uint8_t count = PLAYER_OF(effect->player ^ 1)->grave_count;
    return count >= 5;
}

typedef struct MonsterStats {
    int32_t unknown0;
    int32_t attack;
    int32_t defense;
} MonsterStats;

static Place *PlaceAt(uint32_t player, uint32_t offset) {
    return (Place *)(ADDR(Place_Card) + player * sizeof(Player) + offset);
}

/* wants it when a face up monster of the other player is on the higher side of our best attack in its position
 * and on the lower side of it in the other one */
GAME_FN(0x5b4b90, CDECLCALL, int32_t, Cpu_WantsWindstormOfEtaqua, (Effect *effect)) {
    int32_t best_attack = (int32_t)effect;
    int32_t best_defense;
    MonsterStats stats;

    CALL(Field_GetBestStats, FIELD(uint8_t, effect, 2) & 1, &best_attack, &best_defense, 1);

    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    for (uint32_t place = 0, offset = 0; offset <= 4 * sizeof(Place); place++, offset += sizeof(Place)) {
        Place *spot = PlaceAt(player ^ 1, offset);
        if (spot->card.id == 0 || !spot->face_up)
            continue;

        CALL(Monster_CalcStats, 1 - player, place, &stats);
        player = FIELD(uint8_t, effect, 2) & 1;
        if (PlaceAt(player ^ 1, offset)->defense) {
            if (stats.defense > best_attack && stats.attack < best_attack)
                return 1;
        } else if (stats.attack > best_attack && stats.defense < best_attack) {
            return 1;
        }
    }
    return 0;
}

GAME_FN(0x5b4c90, CDECLCALL, uint32_t, Cpu_WantsToonWorld, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t a;
    int32_t i;
    uint32_t count;
    uint32_t idx;

    if (CALL(Cpu_HasNoCopyOut, param_1, param_2) == 0) {
        return 0;
    }

    a = FIELD(uint8_t, param_1, 2) & 1u;
    i = 0;
    count = FIELD(uint8_t, (uint8_t *)ADDR(Player_HandCount), a * 0xd44u);
    if (count == 0) {
        return 0;
    }

    do {
        idx = FIELD(uint16_t, (uint8_t *)ADDR(Player_Hand),
                    ((uint32_t)i + a * 0x351u) * 4u) & 0xfffu;
        if (CALL(Card_IsToon, idx) != 0) {
            return 1;
        }
        a = FIELD(uint8_t, param_1, 2) & 1u;
        i = i + 1;
        count = FIELD(uint8_t, (uint8_t *)ADDR(Player_HandCount), a * 0xd44u);
    } while (i < (int32_t)count);

    return 0;
}

/* wants it for an opponent monster in attack position that our best monster would beat */
GAME_FN(0x5b4d40, CDECLCALL, uint32_t, Cpu_WantsMesmericControl, (Effect *effect)) {
    uint32_t player = FIELD(volatile uint8_t, effect, 2) & 1u;
    if (CALL(Player_HasMark, 1u - player, KIND_MESMERIC_CONTROL) != 0) {
        return 0;
    }

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    uint32_t best_stat = CALL(Cpu_GetBestStat, player, player, 0xffffffffu, 1, 0);

    uint32_t place = 0;
    uint32_t place_offset = 0;
    do {
        player = FIELD(volatile uint8_t, effect, 2) & 1u;
        uint32_t opponent = (0u - player - 1u) & 1u;
        uint32_t offset = place_offset + opponent * 0xd44u;

        if ((*(uint32_t *)(ADDR(Place_Card) + offset) & 0xfff) != 0 &&
            (*(uint8_t *)(ADDR(Place_Flags) + offset) & 1u) == 0) {
            if ((int32_t)CALL(Monster_Attack, opponent, place) < (int32_t)best_stat) {
                return 1;
            }
        }

        place_offset += 0x90u;
        place++;
    } while (place_offset < 0x2d0u);

    return 0;
}

/* worth it when the other side has monsters that could attack */
GAME_FN(0x5b4df0, CDECLCALL, uint32_t, Cpu_WantsDarkDoor, (Effect *effect, uint32_t value)) {
    if (CALL(Cpu_HasNoCopyOut, effect, value) != 0 &&
        (int32_t)CALL(Field_CountMonstersIf, 1 - effect->player, 0, 1) > 0) {
        return 1;
    }
    return 0;
}

GAME_FN(0x5b4e30, CDECLCALL, uint32_t, Cpu_WantsGroundCollapse, (Effect *effect)) {
    return (int32_t)CALL(Field_CountFreeZones, 1 - effect->player) >= 2;
}

/* wants it when the other player is low on life points, or we have plenty to spare */
GAME_FN(0x5b4e60, CDECLCALL, uint32_t, Cpu_WantsBurningLand, (Effect *effect)) {
    uint32_t player = effect->player;

    if (PLAYER_OF(1 - player)->life <= 500) {
        return 1;
    }
    return PLAYER_OF(player)->life > 1500;
}

GAME_FN(0x5b4ec0, CDECLCALL, uint32_t, Cpu_WantsInfiniteCards, (Effect *effect, uint32_t cause)) {
    if (CALL(Cpu_HasNoCopyOut, effect, cause) != 0
        && PLAYER_OF(effect->player)->hand_count > 5)
        return 1;
    return 0;
}

/* and Nightmare's Steelcage */
GAME_FN(0x5b4f10, CDECLCALL, uint32_t, Cpu_WantsRevealingLight, (uint8_t *param_1)) {
    uint32_t first, second;
    int32_t sum, diff;
    uint16_t w;
    uint32_t dl, uvar1;
    uint32_t r;

    first = CALL(Field_CountKind, (uint32_t)(param_1[2] & 1), 0x4ce);
    second = CALL(Field_CountKind, (uint32_t)(param_1[2] & 1), 0x15b);
    sum = (int32_t)(first + second);

    w = *(uint16_t *)(param_1 + 2);
    dl = (uint32_t)((uint8_t)w & 0x3e);
    uvar1 = (dl < 0x15) ? 1u : 0u;

    diff = sum - (int32_t)uvar1;
    if (diff > 0) {
        return 0;
    }

    r = CALL(Cpu_CompareFields, (uint32_t)(w & 1));
    return ((int32_t)r < 0) ? 1u : 0u;
}

GAME_FN(0x5b4f70, CDECLCALL, uint32_t, Cpu_WantsInsectBarrier, (Effect *effect, uint32_t cause)) {
    if (!CALL(Cpu_HasNoCopyOut, effect, cause))
        return 0;
    return (int32_t)CALL(Field_CountRace, 1 - effect->player, 0xa) > 0;
}

GAME_FN(0x5b4fb0, CDECLCALL, uint32_t, Cpu_WantsMonsterReincarnation, (Effect *effect)) {
    uint32_t kind = CALL(Card_Kind, effect->id, 0);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) > 0;
}

GAME_FN(0x5b4fe0, CDECLCALL, uint32_t, Cpu_WantsLastWill, (Effect *effect)) {
    return PLAYER_OF(effect->player)->places[PLACE_ITSELF].state >> PLAYER_FLAG_LOST_MONSTER & 1;
}

GAME_FN(0x5b5010, CDECLCALL, uint32_t, Cpu_WantsTerrain, (Effect *effect)) {
    return PLACE_OF(effect->player, PLACE_FIELD)->card.id == 0;
}

GAME_FN(0x5b5040, CDECLCALL, uint32_t, Cpu_WantsFusionGate, (Effect *effect, uint32_t cause)) {
    if (effect->part != 0)
        return 1;
    return CALL(Cpu_WantsTerrain, effect, cause);
}

GAME_FN(0x5b5060, CDECLCALL, uint32_t, Cpu_WantsDarkHole, (Effect *effect)) {
    if (CALL(Cpu_WouldLoseNextTurn, effect->player) != 0)
        return 1;
    return (int32_t)CALL(Cpu_CompareFields, effect->player) < 0;
}

/* asks for a Raigeki-like wipe when it would otherwise lose soon, it is behind, or the other side has over two monsters */
GAME_FN(0x5b50a0, CDECLCALL, uint32_t, Cpu_WantsRaigeki, (Effect *effect)) {
    if (CALL(Cpu_WouldLoseNextTurn, FIELD(uint8_t, effect, 2) & 1) != 0)
        return 1;
    if ((int32_t)CALL(Cpu_CompareFields, FIELD(uint8_t, effect, 2) & 1) < 0)
        return 1;
    return (int32_t)CALL(Field_CountMonsters, 1 - (FIELD(uint8_t, effect, 2) & 1)) > 2;
}

GAME_FN(0x5b5100, CDECLCALL, uint32_t, Cpu_WantsFinalDestiny, (Effect *effect)) {
    return (int32_t)CALL(Cpu_CompareFields, effect->player) < 0;
}

/* whether the computer wants Change of Heart: it looks for a monster in its hand worth taking over */
GAME_FN(0x5b5120, CDECLCALL, uint32_t, Cpu_WantsChangeOfHeart, (Effect *effect)) {
    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    if ((int32_t)CALL(Field_CountTributesForSummon, 1 - player, 0xffffffff) <= 0)
        return 0;

    player = FIELD(uint8_t, effect, 2) & 1;
    uint32_t offset = player * 0xd44;
    if (GAME_VAR(uint32_t, ADDR(Player_State) + offset) & (1 << PLAYER_FLAG_NORMAL_SUMMONED))
        return 0;
    uint32_t hand_count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + offset);
    if (hand_count == 0)
        return 0;

    uint32_t i = 0;
    for (;;) {
        uint32_t id = GAME_VAR(uint16_t, ADDR(Player_Hand) + offset + 4 * i) & 0xfff;

        if (CALL(Card_IsMonster, id) != 0) {
            if (CALL(Card_IsSpecialSummonOnly, id) == 0) {
                uint32_t level = CALL(Card_Level, id);
                if ((uint16_t)level > 4) {
                    if ((uint16_t)CALL(Card_Level, id) < 7)
                        return 1;
                    if (CALL(Field_CountMonsters, FIELD(uint8_t, effect, 2) & 1) != 0)
                        return 1;
                }
            }
        }

        player = FIELD(uint8_t, effect, 2) & 1;
        i++;
        offset = player * 0xd44;
        hand_count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + offset);
        if (!((int32_t)i < (int32_t)hand_count))
            break;
    }
    return 0;
}

/* The computer wants Share the Pain when the other side has more monsters than it does. */
GAME_FN(0x5b5230, CDECLCALL, uint32_t, Cpu_WantsShareThePain, (Effect *effect)) {
    uint32_t player = effect->player;
    int32_t other_count = (int32_t)CALL(Field_CountMonsters, 1 - player);
    int32_t own_count = (int32_t)CALL(Field_CountMonsters, player);
    return other_count < own_count;
}

/* The computer wants Mystic Box when the other side has more than one monster. */
GAME_FN(0x5b5270, CDECLCALL, uint32_t, Cpu_WantsMysticBox, (Effect *effect)) {
    int32_t count = (int32_t)CALL(Field_CountMonsters, effect->player);
    return count > 1;
}

/* The computer wants Mr. Volcano when the player opposite the one named in the record has a face up monster with 1800 or more attack. */
GAME_FN(0x5b5290, CDECLCALL, uint32_t, Cpu_WantsMrVolcano, (uint8_t *param)) {
    uint32_t player = 1u - (uint32_t)(param[2] & 1u);

    for (uint32_t place = 0; place < 5; place++) {
        uint8_t *spot = (uint8_t *)&Place_Card + player * sizeof(Player) + place * sizeof(Place);

        if ((*(uint32_t *)spot & 0xfff) != 0 && (spot[6] & 2) != 0) {
            if ((int32_t)CALL(Monster_Attack, player, place) >= 0x708) return 1;
        }
    }
    return 0;
}

/* The computer wants Monster Reborn to bring back something strong of its own, or a worthless card. */
GAME_FN(0x5b5300, CDECLCALL, uint32_t, Cpu_WantsMonsterReborn, (Effect *effect)) {
    if ((int32_t)CALL(Cpu_PickCard, effect->player, effect->id, 0) < 0) return 0;
    uint32_t *entry = (uint32_t *)CALL(Table_GetEntry);
    uint32_t id = *entry & 0xfff;
    int32_t best_a, best_b;
    CALL(Field_GetBestStats, 1 - effect->player, &best_a, &best_b, 1);
    if ((uint16_t)CALL(Card_Attack, id) <= 0x6a4 || (int32_t)(CALL(Card_Attack, id) & 0xffff) <= (best_a > best_b ? best_a : best_b)) {
        if ((uint16_t)CALL(Card_Frame, id) != 1 || CALL(Card_HasFlipEffect, id, -1)) return 0;
    }
    return effect->player == (*entry >> 12 & 1) || !CALL(Cpu_IsWorthLosing, id);
}

GAME_FN(0x5b53e0, CDECLCALL, uint32_t, Cpu_WantsPrematureBurial, (uint8_t *card)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t r = (int32_t)CALL(Cpu_PickCard,
                                    *(volatile uint8_t *)(card + 2) & 1,
                                    (uint32_t)*(uint16_t *)card, 0u);
    if (r < 0) return 0;

    uint32_t entry = CALL(Table_GetEntry);
    uint32_t skip = 1 - (*(volatile uint8_t *)(card + 2) & 1);
    uint32_t id = *(uint32_t *)entry & 0xfff;

    CALL(Field_GetBestStats, skip, (uint32_t)(frame + 0x10), (uint32_t)(frame + 0x8), 1u);

    if ((uint16_t)CALL(Card_Attack, id) > 0x6a4) {
        int32_t a = *(int32_t *)(frame + 0x10);
        int32_t b = *(int32_t *)(frame + 0x8);
        int32_t mx = (a > b) ? a : b;
        uint32_t v = CALL(Card_Attack, id) & 0xffff;
        if ((int32_t)v > mx) return 1;
    }
    if ((uint16_t)CALL(Card_Frame, id) == 1) {
        if (CALL(Card_HasFlipEffect, id, 0xffffffffu) == 0) return 1;
    }
    return 0;
}

/* The computer wants Shallow Grave when the card it would bring back beats what it can already summon.
 * The argument is the effect being considered: its word at 0 is the card, bit 0 of the byte at 2 the player. */
GAME_FN(0x5b5490, CDECLCALL, uint32_t, Cpu_WantsShallowGrave, (uint8_t *effect))
{
    uint32_t best = 0;

    /* what the other player would get back from the graveyard */
    uint8_t byte = *(volatile uint8_t *)(effect + 2);
    uint16_t card_word = *(volatile uint16_t *)effect;
    int32_t picked = (int32_t)CALL(Cpu_PickCard, (uint32_t)(1 - (byte & 1)), (uint32_t)card_word, 0);
    if (picked >= 0) {
        uint32_t entry = CALL(Table_GetEntry);
        uint32_t id = (*(uint32_t *)entry) & 0xfff;
        uint16_t defense = (uint16_t)CALL(Card_Defense, id);
        uint16_t attack = (uint16_t)CALL(Card_Attack, id);
        best = (attack <= defense ? CALL(Card_Defense, id) : CALL(Card_Attack, id)) & 0xffff;
    }

    /* what it would have to give up for it */
    byte = *(volatile uint8_t *)(effect + 2);
    card_word = *(volatile uint16_t *)effect;
    picked = (int32_t)CALL(Cpu_PickCard, (uint32_t)(byte & 1), (uint32_t)card_word, 0);
    if (picked < 0) {
        return 0;
    }

    uint32_t entry = CALL(Table_GetEntry);
    byte = *(volatile uint8_t *)(effect + 2);
    uint32_t id = (*(uint32_t *)entry) & 0xfff;

    /* the original reuses its argument slot for the first output */
    int32_t va = (int32_t)(uintptr_t)effect, vb;
    CALL(Field_GetBestStats, (uint32_t)(1 - (byte & 1)), &va, &vb, 1);
    int32_t on_field = (va > vb) ? va : vb;
    int32_t mine = (int32_t)best;
    if (mine <= on_field) {
        mine = on_field;
    }

    uint32_t attack = CALL(Card_Attack, id);
    if ((uint16_t)attack > 0x6a4) {
        uint32_t defense = CALL(Card_Defense, id) & 0xffff;
        if ((int32_t)defense >= (int32_t)mine) {
            return 1;
        }
    }
    uint32_t frame = CALL(Card_Frame, id);
    if ((uint16_t)frame == 1) {
        return 1;
    }
    return 0;
}

/* whether the computer would use Call of the Haunted: only a strong effect monster that beats the opponent's best */
GAME_FN(0x5b55a0, CDECLCALL, uint32_t, Cpu_WantsCallOfTheHaunted, (Effect *effect)) {
    if ((int32_t)CALL(Cpu_PickCard, effect->player, effect->id, 0) < 0)
        return 0;

    uint32_t kind = *(uint32_t *)(uintptr_t)CALL(Table_GetEntry) & 0xfff;
    uint32_t player = effect->player;
    int32_t *out_attack = (int32_t *)((uint8_t *)guest_frame() + 0x10);
    int32_t *out_defense = (int32_t *)((uint8_t *)guest_frame() + 0x8);
    CALL(Field_GetBestStats, 1 - player, (uint32_t)out_attack, (uint32_t)out_defense, 1);

    uint32_t attack = CALL(Card_Attack, kind);
    if ((uint16_t)attack > 0x6a4) {
        int32_t best = *out_attack > *out_defense ? *out_attack : *out_defense;
        if ((int32_t)(CALL(Card_Attack, kind) & 0xffff) >= best)
            return 1;
    }

    if ((uint16_t)CALL(Card_Frame, kind) != 1)
        return 0;
    if (CALL(Card_HasFlipEffect, kind, 0xffffffff) != 0)
        return 0;
    return 1;
}

/* one entry of the computer's list of cards it might steal with Graverobber */
typedef struct CpuMainEntry {
    uint16_t kind;                  /* the card */
    uint16_t unused;
    uint32_t check;                 /* called with the pick: can the card be used now */
} CpuMainEntry;

/* would the computer play Graverobber: is one of its listed spells lying in the other
 * player's graveyard, and could it be used right now */
GAME_FN(0x5b5650, CDECLCALL, uint32_t, Cpu_WantsGraverobber, (uint8_t *effect)) {
    uint32_t player = (uint32_t)(effect[2] & 1);

    /* the pick the checks run on: a copy of the effect, its card replaced below */
    uint8_t *pick = (uint8_t *)guest_frame() + 0xc;
    for (uint32_t i = 0; i < 20; i++)
        pick[i] = effect[i];

    if ((player ? Player1_LifePoints : Player_LifePoints) <= 2000u)
        return 0;
    if (Cpu_PlayMain == KIND_GRAVEROBBER)
        return 0;

    CpuMainEntry *entry = (CpuMainEntry *)&Cpu_PlayMain;
    for (;;) {
        uint16_t wanted = entry->kind;
        uint32_t id = CALL(Card_FromKind, (uint32_t)wanted);
        *(uint16_t *)pick = (uint16_t)id;
        uint32_t type = CALL(Card_Type, *(uint32_t *)pick);
        if ((uint16_t)type == TYPE_SPELL) {
            uint32_t kind = CALL(Card_Kind, *(uint32_t *)pick);
            uint32_t opponent = 1u - (uint32_t)(effect[2] & 1);
            int32_t count = (int32_t)CALL(Grave_CountKind, opponent, kind);
            if (count != 0) {
                uint32_t check = entry->check;
                uint32_t usable = CALL_CDECL(check, pick, 0u);
                if (usable != 0) {
                    Cpu_GraverobberPick = *(uint16_t *)pick;
                    return 1;
                }
            }
        }
        entry++;
        if (entry->kind == KIND_GRAVEROBBER)
            break;
    }
    return 0;
}

/* is there a monster in this place, and is it standing in attack position */
static int Slot_IsAttackPosition(uint32_t player, uint32_t place)
{
    uint32_t off = player * 0xd44u + place * 0x90u;

    if ((FIELD(uint32_t, (uint8_t *)ADDR(Place_Card), off) & 0xfffu) == 0)
        return 0;
    if ((FIELD(uint8_t, (uint8_t *)ADDR(Place_Flags), off) & 1u) != 0)
        return 0;
    return 1;
}

/* wants Enemy Controller to turn an enemy attacker into defense position when its defense is weaker than the best attack */
GAME_FN(0x5b5720, CDECLCALL, uint32_t, Cpu_WantsEnemyController, (uint8_t *param)) {
    uint32_t player = param[2] & 1u;
    int32_t count = (int32_t)CALL(Field_CountMonsters, 1u - player);

    if (count > 0) {
        int32_t best = 0;
        uint32_t place;

        for (place = 0; place < 5; ++place) {
            player = param[2] & 1u;
            if (Slot_IsAttackPosition(player, place)) {
                int32_t attack = (int32_t)CALL(Monster_Attack, player, place);
                if (best <= attack) {
                    uint32_t attacker = param[2] & 1u;
                    best = (int32_t)CALL(Monster_Attack, attacker, place);
                }
            }
        }

        for (place = 0; place < 5; ++place) {
            uint8_t *stats = (uint8_t *)guest_frame() + 0x10;
            uint32_t side = param[2] & 1u;
            uint32_t other = 1u - side;

            if (Slot_IsAttackPosition(other, place)) {
                CALL(Monster_CalcStats, other, place, stats);
                if ((int32_t)FIELD(uint32_t, stats, 4) >= best && (int32_t)FIELD(uint32_t, stats, 8) < best)
                    return 1u;
            }
        }
    }

    return 0u;
}

GAME_FN(0x5b5830, CDECLCALL, uint32_t, Cpu_WantsShieldAndSword, (uint32_t arg))
{
    int32_t slot0, slot4, slot8;
    int32_t x1, y1, m, x2, y2;
    uint32_t bit1, bit2;
    uint8_t *obj = (uint8_t *)(uintptr_t)arg;

    bit1 = obj[2] & 1;
    CALL(Field_GetBestStats, 1u - bit1, &arg, &slot0, 1);
    bit2 = obj[2] & 1;
    CALL(Field_GetBestStats, bit2, &slot4, &slot8, 1);

    x1 = (int32_t)arg;
    y1 = slot0;
    m = (x1 > y1) ? x1 : y1;
    x2 = slot4;
    if (x2 > m) {
        return 0;
    }
    m = (x1 > y1) ? x1 : y1;
    y2 = slot8;
    return (y2 > m) ? 1u : 0u;
}

/* wants Card Destruction when the opponent's hand holds something good, or its own Magic Thorn is at work */
GAME_FN(0x5b58b0, CDECLCALL, uint32_t, Cpu_WantsCardDestruction, (Effect *effect)) {
    if (PLAYER_OF(1 - effect->player)->hand_count < 2)
        return 0;
    if ((int32_t)CALL(Cpu_FindGoodCard, 1 - effect->player) >= 0)
        return 1;
    return CALL(Field_CountActive, effect->player, KIND_MAGIC_THORN) != 0;
}

GAME_FN(0x5b5920, CDECLCALL, int32_t, Cpu_WantsExchange, (Effect *effect)) {
    int32_t found = (int32_t)CALL(Cpu_FindGoodCard, effect->player ^ 1);
    return found >= 0;
}

/* only while it's behind on life points, and only if a monster worth doubling is out */
GAME_FN(0x5b5950, CDECLCALL, uint32_t, Cpu_WantsMegamorph, (Effect *effect)) {
    uint32_t player = effect->player;
    if (PLAYER_OF(player)->life >= PLAYER_OF(player ^ 1)->life)
        return 0;

    uint32_t target = CALL(Cpu_PickEquipTarget, effect, effect->player, -1, 0);
    if (CALL(Place_CountLinkedKind, effect->player, target, KIND_MEGAMORPH) != 0)
        target = CALL(Cpu_PickEquipTarget, effect, effect->player, target, 0);
    if ((int32_t)target < 0)
        return 0;

    return (int32_t)CALL(Monster_Attack, effect->player, target) >= 1500;
}

GAME_FN(0x5b5a00, CDECLCALL, uint32_t, Cpu_WantsMetalmorph, (uint32_t obj)) {
    uint32_t bit = *(uint8_t *)(obj + 2) & 1;
    uint32_t result = CALL(Field_CountActive, bit, 0x51);
    return ((int32_t)result > 0) ? 1u : 0u;
}

GAME_FN(0x5b5a20, CDECLCALL, uint32_t, Cpu_WantsEquip, (uint8_t *param)) {
    int32_t first;
    int32_t second;
    uint32_t flag;

    flag = param[2] & 1;
    first = (int32_t)CALL(Cpu_PickEquipTarget, (uint32_t)param, flag, 0xffffffffu, 0u);
    if (first < 0)
        return 0;

    flag = param[2] & 1;
    second = (int32_t)CALL(Monster_Attack, flag, (uint32_t)first);
    if (second < 0x514)
        return 0;

    return 1;
}

/* the ones that go on the other player's monsters */
GAME_FN(0x5b5a60, CDECLCALL, uint32_t, Cpu_WantsBadEquip, (Effect *effect)) {
    int32_t target = (int32_t)CALL(Cpu_PickEquipTarget, effect, effect->player ^ 1, -1, 0);
    if (target < 0)
        return 0;
    return (int32_t)CALL(Monster_Attack, effect->player ^ 1, target) >= 1300;
}

/* not a second copy of it */
GAME_FN(0x5b5ab0, CDECLCALL, uint32_t, Cpu_WantsOneEquip, (Effect *effect, uint32_t kind)) {
    if (CALL(Cpu_HasNoCopyOut, effect, kind) && CALL(Cpu_WantsEquip, effect, kind))
        return 1;
    return 0;
}

GAME_FN(0x5b5af0, CDECLCALL, uint32_t, Cpu_WantsCannonSoldier, (Effect *effect)) {
    uint32_t player = effect->player;
    uint32_t count = CALL(Field_CountMonsters, player);
    if ((int32_t)PLAYER_OF(player ^ 1)->life <= (int32_t)(count * 500))
        return 1;
    return (int32_t)CALL(Cpu_PickCheapTribute, player, -1, 0) >= 0;
}

GAME_FN(0x5b5b60, CDECLCALL, uint32_t, Cpu_WantsTimeWizard, (Effect *effect)) {
    return (int32_t)CALL(Cpu_CompareFields, effect->player) <= 0;
}

/* Warrior Elimination and the like */
GAME_FN(0x5b5b80, CDECLCALL, int32_t, Cpu_WantsRaceKiller, (Effect *effect)) {
    return CALL(Effect_CountTargetsOf, effect, effect->player) == 0;
}

GAME_FN(0x5b5ba0, CDECLCALL, uint32_t, Cpu_WantsSuperConductorTyranno, (Effect *effect)) {
    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    if (PLAYER_OF(player ^ 1)->life <= 1200)
        return 1;
    return (int32_t)CALL(Field_CountMonsters, player) >= 3;
}

GAME_FN(0x5b5bf0, CDECLCALL, int32_t, Cpu_WantsCrimsonSentry, (Effect *effect)) {
    if ((int32_t)CALL(Field_CountMonsters, effect->player) < 2)
        return 0;
    if ((int32_t)CALL(Cpu_PickCard, effect->player, effect->id, 0) < 0)
        return 0;

    uint32_t picked = *(uint32_t *)CALL(Table_GetEntry) & 0xfff;
    if (!CALL(Card_IsEffectMonster, picked))
        return 0;
    return picked != effect->id;
}

/* Whether the Eye of Timaeus is worth it: is one of the other player's battle-ready monsters weak enough (1000 to 2000)? */
GAME_FN(0x5b5c60, CDECLCALL, uint32_t, Cpu_WantsEyeOfTimaeus, (uint8_t *plan)) {
    uint8_t *card_table = &GAME_VAR(uint8_t, ADDR(Place_Card));
    uint32_t stats[3] = { 0, 0, 0 };

    uint32_t player = plan[2] & 1;
    if (CALL(Player_CanBattle, player) == 0) {
        return 0;
    }

    uint16_t spot = *(uint16_t *)(plan + 2);
    if (CALL(Monster_CanAttack, spot & 1, (spot >> 1) & 0x1f, 1u) == 0) {
        return 0;
    }

    player = plan[2] & 1;
    uint32_t base = (1 - player) * 0xd44;
    uint32_t offset = 0;
    for (uint32_t place = 0; place < 5; place++) {
        if (*(uint32_t *)(card_table + base + offset) & 0xfff) {
            CALL(Monster_CalcStats, 1 - player, place, stats);
            player = plan[2] & 1;
            base = (1 - player) * 0xd44;
            if (card_table[base + offset + 6] & 1) {
                if ((int32_t)stats[2] >= 1000 && (int32_t)stats[2] < 2000) {
                    return 1;
                }
            } else {
                if ((int32_t)stats[1] >= 1000 && (int32_t)stats[1] < 2000) {
                    return 1;
                }
            }
        }
        offset += 0x90;
    }
    return 0;
}

GAME_FN(0x5b5d60, CDECLCALL, uint32_t, Cpu_WantsValkyrion, (uint32_t plan)) {
    uint32_t player = *(uint8_t *)(plan + 2) & 1;

    if (CALL(Player_CanBattle, player) != 0 && CALL(Field_CountMonsters, 1 - player) == 0) {
        return 1;
    }
    return 0;
}

GAME_FN(0x5b5da0, CDECLCALL, uint32_t, Cpu_WantsCyberStein, (uint32_t plan)) {
    uint32_t player = *(uint8_t *)(plan + 2) & 1;

    if (CALL(Player_CanBattle, player) == 0) {
        return 0;
    }
    if (CALL(Field_CountMonsters, 1 - player) != 0 && (int32_t)CALL(Cpu_CompareFields, player) >= 0) {
        return 0;
    }
    return 1;
}
