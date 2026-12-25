/* Which monsters fuse to what, Polymerization */
#include "../../types/cursor.h"
#include "../../types/events.h"

/* material number index a fusion monster is made from */
GAME_FN(0x5918c0, CDECLCALL, uint16_t, Fusion_GetMaterial, (uint32_t card_id, uint32_t material)) {
    uint32_t kind = CALL(Card_Kind, card_id);
    if ((uint16_t)kind >= KIND_BLUE_EYES_BABY_DRAGON) {
        kind += 0xf830;
    }
    uint32_t which = material & 0xffff;
    uint16_t *pairs = (uint16_t *)&Fusion_Pairs;

    for (uint32_t i = 0; i < 52; i++) {
        uint16_t *pair = pairs + i * 3;
        if ((uint16_t)kind == pair[0]) {
            if (which == 0) {
                return CALL(Card_FromKind, pair[1]);
            }
            if (which == 1) {
                return CALL(Card_FromKind, pair[2]);
            }
        }
    }

    uint16_t *triples = (uint16_t *)&Fusion_Triples;
    for (uint32_t i = 0; i < 3; i++) {
        uint16_t *triple = triples + i * 4;
        if ((uint16_t)kind == triple[0]) {
            if (which == 0) {
                return CALL(Card_FromKind, triple[1]);
            }
            if (which == 1) {
                return CALL(Card_FromKind, triple[2]);
            }
            if (which == 2) {
                return CALL(Card_FromKind, triple[3]);
            }
        }
    }

    return 0;
}

GAME_FN(0x5919b0, CDECLCALL, uint32_t, Fusion_CountMaterials, (uint32_t card)) {
    uint16_t id = (uint16_t)CALL(Card_Kind, card);
    if (id >= 2000) {
        id = (uint16_t)(id - 2000);
    }
    for (uint8_t *entry = (uint8_t *)ADDR(Fusion_Pairs); entry < (uint8_t *)ADDR(Fusion_Triples); entry += 6) {
        if (id == *(uint16_t *)entry) return 2;
    }
    for (uint8_t *entry = (uint8_t *)ADDR(Fusion_Triples); entry < (uint8_t *)ADDR(Ritual_List); entry += 8) {
        if (id == *(uint16_t *)entry) return 3;
    }
    return 0;
}

/* on the table (0x4000) or in the hand (0x8000), a substitute if need be */
GAME_FN(0x591a10, CDECLCALL, uint32_t, Fusion_FindMaterial,
        (uint32_t player, uint32_t kind, uint32_t exclude_a, uint32_t exclude_b)) {
    uint16_t wanted = (uint16_t)kind;
    uint16_t skip_a = (uint16_t)exclude_a;
    uint16_t skip_b = (uint16_t)exclude_b;
    Player *owner = PLAYER_OF(player);

    for (uint32_t i = 0; i < 5; i++) {
        Place *place = PLACE_OF(player, i);
        uint32_t id = place->card.id;
        if (id == 0) continue;
        if (CALL(Monster_IgnoresSpells, player, i) != 0) continue;
        uint32_t code = Card_Serial(place->card.word);
        if (CALL(Card_IsProhibited, id, code) != 0) continue;
        if ((CALL(Card_Kind, id) & 0xffff) != wanted &&
            (CALL(Card_Kind, id) & 0xffff) != (uint32_t)(wanted + 2000)) continue;
        uint32_t result = i + 0x4000;
        if ((uint16_t)result != skip_a && (uint16_t)result != skip_b) return result;
    }

    for (uint32_t i = 0; i < owner->hand_count; i++) {
        Card entry = owner->hand[i];
        uint32_t id = entry.id;
        if (id != 0) {
            uint32_t code = Card_Serial(entry.word);
            if (CALL(Card_IsProhibited, id, code) == 0) {
                if ((CALL(Card_Kind, id) & 0xffff) == wanted ||
                    (CALL(Card_Kind, id) & 0xffff) == (uint32_t)(wanted + 2000)) {
                    uint32_t result = i + 0x8000;
                    if ((uint16_t)result != skip_a && (uint16_t)result != skip_b) return result;
                }
            }
        }
    }

    for (uint32_t i = 0; i < 5; i++) {
        Place *place = PLACE_OF(player, i);
        uint32_t id = place->card.id;
        if (id == 0) continue;
        if (CALL(Monster_IgnoresSpells, player, i) != 0) continue;
        uint32_t code = Card_Serial(place->card.word);
        if (CALL(Card_IsProhibited, id, code) != 0) continue;
        if (CALL(Card_IsFusionSubstitute, id) == 0) continue;
        uint32_t result = i + 0x4000;
        if ((uint16_t)result != skip_a && (uint16_t)result != skip_b) return result;
    }

    for (uint32_t i = 0; i < owner->hand_count; i++) {
        Card entry = owner->hand[i];
        uint32_t id = entry.id;
        if (id != 0) {
            uint32_t code = Card_Serial(entry.word);
            if (CALL(Card_IsProhibited, id, code) == 0) {
                if (CALL(Card_IsFusionSubstitute, id) != 0) {
                    uint32_t result = i + 0x8000;
                    if ((uint16_t)result != skip_a && (uint16_t)result != skip_b) return result;
                }
            }
        }
    }

    return 0xffff;
}

GAME_FN(0x591ca0, CDECLCALL, uint32_t, Fusion_MaterialId, (uint32_t player, uint32_t material)) {
    if ((material & 0x8000u) != 0) {
        return PLAYER_OF(player)->hand[material & 0xfff].id;
    }
    if ((material & 0x4000u) != 0) {
        return PLACE_OF(player, material & 0xfff)->card.id;
    }
    return material & 0xffff0000u;
}

/* one entry of the fusion tables: the fusion monster and the cards it is made of */
typedef struct FusionPair {
    uint16_t monster;
    uint16_t material1;
    uint16_t material2;
} FusionPair;
_Static_assert(sizeof(FusionPair) == 6, "FusionPair");

typedef struct FusionTriple {
    uint16_t monster;
    uint16_t material1;
    uint16_t material2;
    uint16_t material3;
} FusionTriple;
_Static_assert(sizeof(FusionTriple) == 8, "FusionTriple");

#define IS_SUBSTITUTE(side, material) \
    (CALL(Card_IsFusionSubstitute, CALL(Fusion_MaterialId, side, material) & 0xffff) != 0)

/* is this material a monster on the table whose place can be used again? */
#define FREES_ZONE(side, material) \
    (((material) & 0x4000) != 0 && CALL(Zone_IsUsable, side, (material) & 0xfff) != 0)

/* can this fusion monster be made with what the player has? materials gets where each one lies */
GAME_FN(0x591d10, CDECLCALL, uint32_t, Fusion_CanMake, (uint32_t side, uint32_t card, uint16_t *materials))
{
    if ((uint16_t)CALL(Card_Type, card) >= TYPE_TRAP)
        return 0;
    if ((uint16_t)CALL(Card_Frame, card) != 2)
        return 0;

    uint32_t kind = CALL(Card_Kind, card);
    if ((uint16_t)kind >= KIND_BLUE_EYES_BABY_DRAGON)
        kind += 0xf830;     /* 0x7d0 less, in 16 bits */
    uint16_t monster = (uint16_t)kind;

    if (CALL(Card_IsProhibited, card & 0xffff, 0xffffffff) != 0)
        return 0;

    uint32_t i = 0;
    int found = 0;
    for (const uint16_t *entry = (const uint16_t *)&Fusion_Pairs;;) {
        if (*entry == monster) {
            found = 1;
            break;
        }
        entry += 3;
        i++;
        if ((int32_t)entry >= ADDR(Fusion_Triples))
            break;
    }

    if (found) {
        /* both are read before the first call */
        FusionPair pair = ((const FusionPair *)&Fusion_Pairs)[i];
        uint32_t first = CALL(Fusion_FindMaterial, side, pair.material1, 0xffffffff, 0xffffffff);
        materials[1] = (uint16_t)first;
        uint32_t second = CALL(Fusion_FindMaterial, side, pair.material2, first, 0xffffffff);
        materials[0] = (uint16_t)second;
        if ((uint16_t)second == 0xffff || materials[1] == 0xffff)
            return 0;

        if (IS_SUBSTITUTE(side, second) && IS_SUBSTITUTE(side, materials[1]))
            return 0;
        if ((int32_t)CALL(Field_FindFreeZone, side) >= 0)
            return 1;
        if (FREES_ZONE(side, materials[0]))
            return 1;
        return FREES_ZONE(side, materials[1]);
    } else {
        uint32_t j = 0;
        for (const uint16_t *entry = (const uint16_t *)&Fusion_Triples; *entry != monster;) {
            entry += 4;
            j++;
            if ((int32_t)entry >= ADDR(Ritual_List))
                return 0;
        }

        FusionTriple triple = ((const FusionTriple *)&Fusion_Triples)[j];
        uint32_t first = CALL(Fusion_FindMaterial, side, triple.material1, 0xffffffff, 0xffffffff);
        materials[2] = (uint16_t)first;
        uint32_t second = CALL(Fusion_FindMaterial, side, triple.material2, first, 0xffffffff);
        materials[1] = (uint16_t)second;
        uint32_t third = CALL(Fusion_FindMaterial, side, triple.material3, materials[2], second);
        materials[0] = (uint16_t)third;
        if (materials[0] == 0xffff || materials[1] == 0xffff || materials[2] == 0xffff)
            return 0;

        /* no two of them may both be substitutes */
        if (IS_SUBSTITUTE(side, third) && IS_SUBSTITUTE(side, materials[1]))
            return 0;
        if (IS_SUBSTITUTE(side, materials[0]) && IS_SUBSTITUTE(side, materials[2]))
            return 0;
        if (IS_SUBSTITUTE(side, materials[1]) && IS_SUBSTITUTE(side, materials[2]))
            return 0;
        if ((int32_t)CALL(Field_FindFreeZone, side) >= 0)
            return 1;
        return FREES_ZONE(side, materials[0]) || FREES_ZONE(side, materials[1]) || FREES_ZONE(side, materials[2]);
    }
}

/* whether one of the cards still needed for a fusion is this card */
GAME_FN(0x592040, CDECLCALL, uint32_t, Fusion_StillNeeds, (uint32_t card))
{
    uint16_t *needed = &Fusion_Needed;
    uint32_t count = (Discard_Left >> 24) & 3;

    if (count == 0) return 0;

    for (int i = 0; i < (int)((Discard_Left >> 24) & 3); ++i) {
        uint16_t entry = needed[i];
        if (entry != 0) {
            uint32_t a = CALL(Card_Kind, (uint32_t)entry) & 0xffff;
            uint32_t b = CALL(Card_Kind, card) & 0xffff;

            if ((int32_t)b >= 2000) b -= 2000;
            if ((int32_t)a >= 2000) a -= 2000;
            if (a == b) return 1;
        }
    }
    return 0;
}

/* takes a chosen material off the list of what's still needed */
GAME_FN(0x5920d0, CDECLCALL, void, Fusion_CrossOff, (uint32_t param)) {
    uint16_t *needed = (uint16_t *)ADDR(Fusion_Needed);
    if ((Discard_Left >> 24) & 3) {
        for (int32_t i = 0; i < ((Discard_Left >> 24) & 3); ++i) {
            uint16_t card = needed[i];
            if (card == 0) continue;
            uint32_t kind = (uint16_t)CALL(Card_Kind, card);
            uint32_t param_kind = (uint16_t)CALL(Card_Kind, param);
            if (kind >= 0x7d0) kind -= 0x7d0;
            if (param_kind >= 0x7d0) param_kind -= 0x7d0;
            if (kind == param_kind) {
                needed[i] = 0;
                return;
            }
        }
    }
    if (CALL(Card_IsFusionSubstitute, param & 0xffff) == 0) return;
    if (((Discard_Left >> 24) & 3) == 0) return;
    for (int32_t i = 0; i < ((Discard_Left >> 24) & 3); ++i) {
        uint16_t card = needed[i];
        if (card != 0 && CALL(Card_IsFusionSubstitute, card) != 0) {
            needed[i] = 0;
            return;
        }
    }
}

/* counts down the two-bit number of materials still to pick, in bits 26-27 of Discard_Left */
static uint32_t Fusion_CountDown(uint32_t word)
{
    return word ^ ((((word & 0xfc000000) - 1) ^ word) & 0x0c000000);
}

/* reads Duel_Seats as a whole word */
static uint32_t Computer_Plays(uint32_t player)
{
    return ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> player & 1;
}

/* Fusion Gate too */
GAME_FN(0x5921c0, CDECLCALL, uint16_t, Run_Polymerization, (Effect *effect, uint32_t cause)) {
    uint32_t w = effect->from;
    uint32_t player = ((w >> 14) & 1u) ^ (w & 1u);
    uint32_t side = player ? 0x8000u : 0u;

    if (effect->negated)
        return 0;

    switch ((uint32_t)Ask_RunStep) {
    case 0x62:
    case 0x63: {
        uint32_t third = (Discard_Left & 0x03000000) == 0x03000000 ? (&Fusion_Needed)[2] : 0;
        uint32_t third_kind = CALL(Card_Kind, third);
        uint32_t second_kind = CALL(Card_Kind, (&Fusion_Needed)[1]);
        uint32_t first_kind = CALL(Card_Kind, (&Fusion_Needed)[0]);
        CALL(Event_Post, side | EVENT_FUSION_CARDS, first_kind, second_kind, third_kind);

        uint32_t fusion_kind = CALL(Card_Kind, Discard_Left >> 8);
        CALL(Event_Post, side | EVENT_SHOW_FUSION, fusion_kind, 0, 0);

        uint32_t entry = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, player, entry, 1, 1, 0xc, player);
        return 0x61;
    }

    case 0x64: {
        uint32_t left = Discard_Left;
        if (((left >> 2) & 0x03000000) == (left & 0x03000000)) {
            for (uint32_t i = (left >> 24) & 3; i != 0; i--) {
                uint16_t picked = (&Fusion_Chosen)[i - 1];
                uint32_t from = (picked & 0x8000) ? PLACE_HAND : PLACE_MONSTER;
                CALL(Event_Post, side | 0x59, from, picked & 0xff, 0);
            }
        }

        if ((Discard_Left & 0x0c000000) == 0)
            return 0x63;

        uint32_t word = Discard_Left;
        uint32_t next = Fusion_CountDown(word);
        uint32_t cur = (next >> 26) & 3;
        uint16_t picked = (&Fusion_Chosen)[cur];
        Discard_Left = next;

        if ((picked & 0x8000) == 0) {
            if (picked & 0x4000) {
                uint32_t index = picked & 0xff;
                CALL(Event_Post, side | 0x5a, PLACE_MONSTER, index, 0);

                uint32_t spot = (Discard_Left >> 26) & 3;
                (&Fusion_Needed)[spot] = PLACE_OF(player, index)->card.id;

                if ((uint16_t)CALL(Card_Kind, effect->id) != KIND_FUSION_GATE) {
                    CALL(Place_UseAsMaterial, player, index);
                    return 0x64;
                }
                CALL(Place_BanishBy, effect, player, index, 0x10);
            }
            return 0x64;
        }

        uint32_t index = picked & 0xff;
        for (uint32_t i = 0; i < cur; i++) {
            uint16_t other = (&Fusion_Chosen)[i];
            if ((other & 0x8000) != 0 && index < (other & 0xff))
                (&Fusion_Chosen)[i] = other - 1;
        }

        CALL(Event_Post, side | 0x5a, PLACE_HAND, index, 0);
        CALL(Player_PayChainEnergy, player);

        uint32_t spot = (Discard_Left >> 26) & 3;
        (&Fusion_Needed)[spot] = PLAYER_OF(player)->hand[index].id;

        if ((uint16_t)CALL(Card_Kind, effect->id) == KIND_FUSION_GATE) {
            uint32_t card = CALL(Card_At, player, PLACE_HAND, index);
            CALL(Card_Banish, player, card, 0x10);
        } else {
            uint32_t card = CALL(Card_At, player, PLACE_HAND, index);
            CALL(Hand_SendToGrave, player, card, 0x20);
        }
        return 0x64;
    }

    case 0x7d: {
        if (Input_Pressed & INPUT_CANCEL) {
            CALL(PlaceMarks_ClearBusy);
            return 0x7e;
        }

        uint32_t pickable = PICK_HAND | PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE;
        if (CALL(Pick_ClickedOn, pickable) == 0)
            return 0x7d;

        uint32_t word;
        if (Cursor_Place == PLACE_MONSTER) {
            word = (&Place_Card)[Cursor_Index * 0x24 + player * 0x351];
        } else {
            if (Cursor_Place != PLACE_HAND)
                return 0x7d;
            word = (&Player_Hand)[Cursor_Index + player * 0x351];
        }
        uint32_t id = word & 0xfff;
        uint32_t serial = ((word >> 24 & 0x7f) * 2) + (word >> 12 & 1);

        if (CALL(Card_IsProhibited, id, serial) != 0)
            return 0x7d;
        if (id == 0)
            return 0x7d;

        int32_t r;
        int b;
        uint32_t u8, u7, u6;
        uint32_t item = id;

        r = (int32_t)CALL(Fusion_StillNeeds, item);
        b = (r != 0);

        r = (int32_t)CALL(Card_IsFusionSubstitute, item);
        if (r != 0)
            b = ((Discard_Left & 0xf0000000u) == 0u);

        {
            uint32_t mode = Cursor_Place;
            uint32_t cur = (Discard_Left >> 26) & 3u;
            if (mode == 0u) {
                (&Fusion_Chosen)[cur] =
                    (uint16_t)(Cursor_Index | 0x4000u);
            } else if (mode == 0xbu) {
                (&Fusion_Chosen)[cur] =
                    (uint16_t)(Cursor_Index | 0x8000u);
            }
        }

        u8 = (Discard_Left >> 26) & 3u;
        u6 = u8 + 1u;
        u7 = (Discard_Left >> 24) & 3u;

        if (u6 < u7) {
            uint32_t cnt = u7 - u6;
            uint32_t j = u6;
            do {
                if ((&Fusion_Chosen)[j] ==
                    (&Fusion_Chosen)[u8]) {
                    b = 0;
                }
                j++;
                cnt--;
            } while (cnt != 0);
        }

        r = (int32_t)CALL(Field_FindFreeZone, player);
        {
            uint32_t fcur = Discard_Left;
            if ((r < 0) &&
                (((fcur >> 26) & 3u) == (((fcur >> 24) & 3u) - 1u))) {
                if (Cursor_Place != 0u)
                    return 0x7d;
                r = (int32_t)CALL(Zone_IsUsable,
                                        Cursor_Player,
                                        Cursor_Index);
                if (r == 0)
                    return 0x7d;
            }
        }

        if (!b)
            return 0x7d;

        r = (int32_t)CALL(Pick_IsConfirmed);
        if (r == 0)
            return 0x7d;

        CALL(Fusion_CrossOff, item);

        r = (int32_t)CALL(Card_IsFusionSubstitute, item);
        if (r != 0) {
            uint32_t f2 = Discard_Left;
            Discard_Left =
                ((f2 & 0xf0000000u) + 0x10000000u) ^ (f2 & 0x0fffffffu);
        }

        CALL(PlaceMarks_AddFusion, player,
                   Cursor_Place,
                   Cursor_Index);

        if ((Discard_Left & 0x0c000000u) == 0u) {
            uint32_t f3 = Discard_Left;
            Discard_Left =
                ((f3 & 0x03000000u) << 2) | (f3 & 0xf3ffffffu);
            return 0x64;
        }
        goto common_decrement;
    }

    case 0x7e:
        break;

    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, effect->id);
        CALL(Selection_Open, player, 6, (uint16_t)kind, 0);
        return 0x7e;
    }

    case 0x80: {
        int32_t can = (int32_t)CALL(CanUse_Polymerization, effect, cause, 0);
        if (can == 0)
            return 0;

        if (!Computer_Plays(player)) {
            CALL(Dialog_SetText, 0x5b);
            return 0x7f;
        }

        uint32_t pick = ((uint32_t)can & 0xffff0000) | effect->id;
        return (int32_t)CALL(Cpu_PickCard, player, pick, 0) < 0 ? 0 : 0x7e;
    }

    default:
        return 0;
    }

    {
        uint32_t ptr = CALL(Table_GetEntry);
        uint32_t got = *(uint32_t *)(uintptr_t)ptr;
        uint32_t old = Discard_Left;

        Discard_Left =
            ((got & 0xfffu) << 8) | (old & 0xff0000ffu);

        if ((int32_t)CALL(Fusion_CanMake, player,
                                Discard_Left >> 8,
                                ADDR(Fusion_Chosen)) == 0) {
            return 0;
        }

        {
            uint32_t n = CALL(Fusion_CountMaterials,
                                    Discard_Left >> 8) & 3u;
            uint32_t old2 = Discard_Left;
            Discard_Left =
                (n << 26) | (n << 24) | (old2 & 0x00ffffffu);

            if (((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3u) >> player) & 1u) != 0u)
                return 0x64;

            if (n == 2u)
                CALL(Dialog_SetText, 0x5cu);
            else if (n == 3u)
                CALL(Dialog_SetText, 0x5du);

            {
                uint32_t cnt = (Discard_Left >> 24) & 3u;
                uint32_t i;
                for (i = 0; i < cnt; i++) {
                    uint16_t st = (&Fusion_Chosen)[i];
                    uint16_t val = 0;

                    if ((st & 0x8000u) != 0u) {
                        val = (uint16_t)((&Player_Hand)[
                                  player * 0x351u + (uint32_t)(st & 0xffu)] & 0xfffu);
                    }
                    if ((st & 0x4000u) != 0u) {
                        val = (uint16_t)((&Place_Card)[
                                  (uint32_t)(st & 0xffu) * 0x24u + player * 0x351u] & 0xfffu);
                    }
                    (&Fusion_Needed)[i] = val;
                }
            }
        }
    }

common_decrement:
    {
        uint32_t f = Discard_Left;
        Discard_Left =
            f ^ (((((f & 0xfc000000u) - 1u) ^ f)) & 0x0c000000u);
    }
    return 0x7d;
}
