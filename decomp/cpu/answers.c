/* Answering the other player's cards and attacks */
#include "../types/duel.h"

/* does one of the played effect's targets point at this card of ours */
static int target_is_here(const Effect *mine, uint32_t target)
{
    return (uint8_t)target == mine->player &&
           (uint8_t)(target >> 8) == mine->place;
}

/* the card being played hits this one, so it may as well be used now */
GAME_FN(0x5b3480, CDECLCALL, uint32_t, Cpu_IsAboutToLose, (const Effect *mine, const Effect *played)) {
    uint32_t kind;
    uint32_t target;
    int i;

    if (played == NULL)
        return 0;

    kind = CALL(Card_Kind, played->id) & 0xffff;

    if (kind > KIND_GRYPHON_WING) {
        if (kind > KIND_DRIVING_SNOW) {
            if (kind != KIND_NOBLEMAN_OF_EXTERMINATION && kind != KIND_BAIT_DOLL)
                return 0;
        } else {
            if (kind >= KIND_GUST)
                goto check_target;
            if (kind == KIND_FINAL_DESTINY)
                return 1;
            if (kind != KIND_MYSTICAL_SPACE_TYPHOON && kind != KIND_DUST_TORNADO)
                return 0;
        }
    } else {
        if (kind >= KIND_HEAVY_STORM)
            return 1;

        if (kind > KIND_TIGER_DRAGON) {
            if (kind == KIND_HARPIES_FEATHER_DUSTER)
                return 1;
            if (kind != KIND_REMOVE_TRAP && kind != KIND_DE_SPELL)
                return 0;
        } else if (kind == KIND_TIGER_DRAGON) {
            for (i = 0; i < 2; i++) {
                target = CALL(Effect_GetTarget, played, i);
                if (target_is_here(mine, target))
                    return 1;
            }
            return 0;
        } else {
            if (kind != KIND_TOY_MAGICIAN && kind != KIND_TRAP_MASTER &&
                kind != KIND_BROTHERHOOD_OF_THE_FIRE_FIST_GORILLA)
                return 0;
        }
    }

check_target:
    target = CALL(Effect_GetTarget, played, 0);
    return target_is_here(mine, target) ? 1 : 0;
}

/* on its own monsters */
GAME_FN(0x5b35a0, CDECLCALL, uint32_t, Cpu_UseBeforeLost, (Effect *mine, const Effect *played)) {
    if (played == NULL)
        return 0;
    if (CALL(Effect_CountTargetsOf, mine, mine->player) == 0)
        return 0;
    return CALL(Cpu_IsAboutToLose, mine, played);
}

/* like Cpu_UseBeforeLost, but on the other player's cards */
GAME_FN(0x5b35e0, CDECLCALL, uint32_t, Cpu_UseBeforeLostOnOpponent, (Effect *mine, const Effect *played)) {
    if (played == NULL)
        return 0;
    if (CALL(Effect_CountTargetsOf, mine, 1 - mine->player) == 0)
        return 0;
    return CALL(Cpu_IsAboutToLose, mine, played);
}

/* the effect the card's own checks are run on: who uses it, from where, and its serial number */
static void init_response(Effect *effect, uint32_t id, uint32_t from, uint32_t card_word)
{
    effect->id = id;
    effect->from = from;
    effect->flags = Card_Serial(card_word) << 5 & 0x1fe0;
    for (uint32_t i = 0; i < 5; i++) effect->targets[i] = 0;
    effect->value = 0;
}

/* notes in the menu that the computer uses the card at this place */
static void pick_response(uint32_t place, uint32_t spot, uint32_t player, uint32_t id)
{
    Menu_Cursor &= 0xff;
    Menu_Card = (uint16_t)id;

    uint32_t serial = Card_Serial(GAME_VAR(uint32_t, spot));
    uint8_t old_serial = GAME_VAR(uint8_t, ADDR(Menu_Serial));
    Menu_Serial ^= (uint16_t)((serial ^ old_serial) & 0xff);

    int32_t at = (int32_t)place;
    uint32_t row = (uint32_t)(at / 5);
    uint8_t old_place = GAME_VAR(uint8_t, ADDR(Menu_Place));
    Menu_Place = (uint16_t)((((player & 1) << 8) | old_place) ^ (row * 5) << 9);

    uint32_t column = (uint32_t)(at % 5);
    uint8_t old_index = GAME_VAR(uint8_t, ADDR(Menu_Index));
    Menu_Index ^= (uint16_t)(((column & 0xff) ^ old_index) & 0xff);

    uint32_t state = GAME_VAR(uint32_t, ADDR(Menu_State));
    Menu_State = (uint16_t)((state & 0xff9f) | 0x1a);
}

GAME_FN(0x5b3620, CDECLCALL, uint32_t, Cpu_TryResponse,
        (uint32_t player, uint32_t card, uint32_t cause)) {
    uint32_t id = CALL(Card_FromKind, GAME_VAR(uint16_t, card)) & 0xffff;

    if (CALL(Card_IsNegated, player, PLACE_SPELL, id) != 0) {
        return 0;
    }

    uint32_t count = GAME_VAR(uint32_t, ADDR(Chain_Count)) & 0xffff;
    for (int32_t i = 0; i < (int32_t)count; i++) {
        if ((*(uint8_t *)&CHAIN[i].from & 1) == player) {
            if (CHAIN[i].id == (uint16_t)id) return 0;
        }
    }

    if (CALL(Card_IsMonster, id) != 0) {
        uint32_t pbit = player & 1u;
        uint32_t poff = pbit * 0xd44u;
        uint32_t ptr = ADDR(Place_Card) + poff;
        int32_t idx;

        for (idx = 0; idx <= 4; ++idx, ptr += 0x90u) {
            uint32_t entry = ((Place *)ptr)->card.word;
            Effect act;

            if ((entry & 0xfff) != id) continue;
            if (!((uint8_t)((Place *)ptr)->flags & 2)) continue;

            init_response(&act, id, pbit | (((uint32_t)idx & 0x1fu) << 1), entry);

            if (CALL(Effect_CanUseFaceUp, &act, cause) == 0) continue;
            if (CALL_CDECL(GAME_VAR(uint32_t, card + 4), &act, cause) == 0) continue;

            pick_response((uint32_t)idx, ptr, player, id);
            return 1;
        }
        return 0;
    } else {
        uint32_t pbit = player & 1u;
        uint32_t poff = pbit * 0xd44u;
        uint32_t ptr = ADDR(SpellPlace_Card) + poff;
        int32_t idx;

        for (idx = 5; idx <= 10; ++idx, ptr += 0x90u) {
            uint32_t entry = GAME_VAR(uint32_t, ptr);
            Effect act;
            uint32_t usable;

            if ((entry & 0xfffu) != id) continue;

            init_response(&act, id, pbit | (((uint32_t)idx & 0x1fu) << 1), entry);

            if ((GAME_VAR(uint8_t, ptr + 6) & 2u) != 0) {
                usable = CALL(Effect_CanUseFaceUp, &act, cause);
            } else {
                usable = CALL(Effect_CanUseSet, &act, cause);
            }
            if (usable == 0) continue;
            if (CALL_CDECL(GAME_VAR(uint32_t, card + 4), &act, cause) == 0) continue;

            pick_response((uint32_t)idx, ptr, player, id);
            return 1;
        }

        {
            uint32_t raw = GAME_VAR(uint16_t, card);
            int32_t found = (int32_t)CALL(Hand_FindKind, player, raw);
            uint32_t at;
            uint32_t in_hand;
            uint32_t entry;
            Effect act;

            if (found < 0) return 0;

            at = (uint32_t)found + pbit * 0x351u;
            in_hand = ADDR(Player_Hand) + at * 4u;
            entry = GAME_VAR(uint32_t, in_hand);

            init_response(&act, id, pbit | PLACE_HAND << 1, entry);

            if (CALL(Effect_CanUseSet, &act, cause) == 0) return 0;
            if (CALL_CDECL(GAME_VAR(uint32_t, card + 4), &act, cause) == 0) return 0;

            Menu_Cursor &= 0xff;
            Menu_Card = (uint16_t)id;

            {
                uint32_t again = GAME_VAR(uint32_t, in_hand);
                uint32_t val = Card_Serial(again);
                uint8_t old0e = GAME_VAR(uint8_t, ADDR(Menu_Serial));
                uint16_t dx0e = (uint16_t)((val ^ (uint32_t)old0e) & 0xffu);
                uint8_t old0c = GAME_VAR(uint8_t, ADDR(Menu_Index));
                uint8_t old0a = GAME_VAR(uint8_t, ADDR(Menu_Place));
                uint32_t v4 = GAME_VAR(uint32_t, ADDR(Menu_State));
                uint16_t ax0a = (uint16_t)(
                    (((uint32_t)((player & 1u) | 0x16u)) << 8) | (uint32_t)old0a
                );
                uint16_t dx0c = (uint16_t)(
                    ((((uint32_t)found) & 0xffu) ^ (uint32_t)old0c) & 0xffu
                );

                Menu_Place = ax0a;
                Menu_Serial =
                    (uint16_t)(Menu_Serial ^ dx0e);
                Menu_Index =
                    (uint16_t)(Menu_Index ^ dx0c);

                v4 = (v4 & 0xff9fu) | 0x1au;
                Menu_State = (uint16_t)v4;
            }

            return 1;
        }
    }
}

/* tries every prepared response in the table until one fires for this trigger */
GAME_FN(0x5b3b50, CDECLCALL, uint32_t, Cpu_PickTriggered, (uint32_t value)) {
    for (uint32_t entry = 0; entry < 76; entry++) {
        if (CALL(Cpu_TryResponse, value, ADDR(Cpu_Responses) + entry * 8, 0) != 0) {
            return 1;
        }
    }
    return 0;
}

/* the chain responses at the end of the table are tried first, then the trigger responses */
GAME_FN(0x5b3b90, CDECLCALL, uint32_t, Cpu_PickChain, (uint32_t player, uint16_t *card)) {
    uint16_t bits = card[1];
    if ((((bits >> 14) & 1) ^ (bits & 1)) == player) {
        if (CALL(Card_IsMonster, card[0]) == 0) {
            if ((uint16_t)CALL(Card_Kind, card[0]) != KIND_FAIRY_BOX) {
                return 0;
            }
        }
    }
    for (uint32_t entry = ADDR(Cpu_ChainResponses); entry < ADDR(Cpu_PlayFirst); entry += 8) {
        if (CALL(Cpu_TryResponse, player, entry, card) != 0) {
            return 1;
        }
    }
    for (uint32_t entry = ADDR(Cpu_Responses); entry < ADDR(Cpu_ChainResponses); entry += 8) {
        if (CALL(Cpu_TryResponse, player, entry, card) != 0) {
            return 1;
        }
    }
    return 0;
}

/* what Effect_CanUseAt looks at: one spell and trap card of the table, as an Effect */
typedef struct CardProbe {
    uint16_t id;          /* 0x00 */
    uint8_t player;       /* 0x02  who the card belongs to */
    uint8_t pad;          /* 0x03  the rest of Effect.from, empty */
    uint16_t serial;      /* 0x04  the card's serial number where Effect.flags keeps it */
    uint16_t target0;     /* 0x06  Effect.targets, all empty */
    uint16_t target1;     /* 0x08 */
    uint16_t target2;     /* 0x0a */
    uint16_t target3;     /* 0x0c */
    uint16_t target4;     /* 0x0e */
    uint16_t value_low;   /* 0x10  Effect.value, empty */
    uint16_t value_high;  /* 0x12 */
} CardProbe;
_Static_assert(offsetof(CardProbe, serial) == 0x04 && offsetof(CardProbe, target0) == 0x06 &&
               offsetof(CardProbe, value_high) == 0x12 && sizeof(CardProbe) == 0x14, "CardProbe");

/* is there a card of this kind among the set spells and traps whose effect could be used now? */
GAME_FN(0x5b3c30, CDECLCALL, uint32_t, Cpu_HasUsable, (uint32_t player, uint32_t kind)) {
    Place *place = &PLAYER_OF(player)->places[PLACE_SPELL];
    for (int spot = PLACE_SPELL; spot < 10; spot++, place++) {
        uint32_t word = place->card.word;
        if ((word & 0xfff) == 0) {
            continue;
        }
        CardProbe probe;
        probe.target0 = 0;
        probe.target1 = 0;
        probe.target2 = 0;
        probe.target3 = 0;
        probe.target4 = 0;
        probe.value_low = 0;
        probe.value_high = 0;
        probe.id = word & 0xfff;
        probe.pad = 0;
        probe.serial = (Card_Serial(word) << 5) & 0x1fe0;
        probe.player = player & 1;
        if ((uint16_t)CALL(Card_Kind, probe.id) == (uint16_t)kind) {
            if (CALL(Effect_CanUseAt, &probe, player, player, spot) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* the other side's attack minus its own is more than its life points */
GAME_FN(0x5b3d30, CDECLCALL, uint32_t, Cpu_WouldLoseNextTurn, (uint32_t player)) {
    uint32_t own = CALL(Cpu_SumAttack, player, player);
    uint32_t other = CALL(Cpu_SumAttack, player, 1 - player);
    return (int32_t)(other - own) >= (int32_t)PLAYER_OF(player)->life;
}
