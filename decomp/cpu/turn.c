/* The computer's turn step by step */
#include "../cards.h"
#include "../types/cpu.h"

typedef struct PlayRequest {
    uint16_t kind;
    uint16_t unknown2;
    uint32_t wants;         /* called with the effect the card would have */
} PlayRequest;

/* the card the computer decided to use goes into the menu. The menu's words are written whole, so that the byte
 * next to each value stays */
static void PickCard(uint32_t card, const Card *source) {
    Menu_Cursor &= 0xff;
    Menu_Card = (uint16_t)card;
    Menu_Serial ^= (uint16_t)((Card_Serial(source->word) ^ GAME_VAR(uint8_t, ADDR(Menu_Serial))) & 0xff);
}

static void PickIndex(uint32_t index) {
    Menu_Index ^= (uint16_t)((index ^ GAME_VAR(uint8_t, ADDR(Menu_Index))) & 0xff);
}

/* Menu_Place's high byte: the player and the place */
static void PickSpot(uint32_t spot) {
    Menu_Place = (uint16_t)((spot << 8) | GAME_VAR(uint8_t, ADDR(Menu_Place)));
}

static void PickAction(void) {
    Menu_State = (uint16_t)((GAME_VAR(uint32_t, ADDR(Menu_State)) & 0xff9f) | 0x1e);
}

/* a card on the table: the row is the place, the position in it the index */
static void PickOnTable(uint32_t card, uint32_t player, int32_t place, const Card *source) {
    PickCard(card, source);
    Menu_Place = (uint16_t)((((player & 1) << 8) | GAME_VAR(uint8_t, ADDR(Menu_Place))) ^ (uint32_t)(place / 5 * 5) << 9);
    PickIndex(place % 5);
    PickAction();
}

/* uses the card the request asks for, from the table if it lies there, otherwise from the hand */
GAME_FN(0x5b5e00, CDECLCALL, uint32_t, Cpu_TryPlay, (uint32_t player, PlayRequest *request)) {
    uint16_t words[10];
    Effect *effect = (Effect *)words;
    uint32_t card, seat, place, word;
    Place *spot;
    int32_t index;
    int k;

    card = CALL(Card_FromKind, request->kind) & 0xffff;
    if (CALL(Card_IsNegated, player, PLACE_SPELL, card))
        return 0;

    seat = (player & 1) * sizeof(Player);

    if (CALL(Card_IsMonster, card)) {
        for (place = 0; (int32_t)place <= 4; place++) {
            spot = (Place *)(ADDR(Place_Card) + seat + place * sizeof(Place));
            word = spot->card.word;
            if ((word & 0xfff) == card && spot->face_up) {
                for (k = 0; k < 10; k++) words[k] = 0;
                effect->id = card;
                effect->player = player;
                effect->place = place;
                effect->part = 1;
                effect->serial = Card_Serial(word);
                if (CALL(Effect_CanUseFaceUp, words, 0) != 0 &&
                    CALL_CDECL(request->wants, words, 0) != 0) {
                    PickOnTable(card, player, place, &spot->card);
                    return 1;
                }
            }
        }
        return 0;
    }

    for (place = 5; (int32_t)place <= 10; place++) {
        spot = (Place *)(ADDR(Place_Card) + seat + place * sizeof(Place));
        word = spot->card.word;
        if ((word & 0xfff) == card) {
            for (k = 0; k < 10; k++) words[k] = 0;
            effect->id = card;
            effect->player = player;
            effect->place = place;
            effect->serial = Card_Serial(word);
            if (CALL(Effect_CanUseAt, words, player, player, place) != 0 &&
                CALL_CDECL(request->wants, words, 0) != 0) {
                PickOnTable(card, player, place, &spot->card);
                return 1;
            }
        }
    }

    index = (int32_t)CALL(Hand_FindKind, player, request->kind);
    if (index < 0)
        return 0;

    {
        uint32_t side = player & 1;
        Card *in_hand = (Card *)(ADDR(Player_Hand) + (side * 0x351 + (uint32_t)index) * 4);
        for (k = 0; k < 10; k++) words[k] = 0;
        effect->id = card;
        effect->player = side;
        effect->place = PLACE_HAND;
        effect->serial = Card_Serial(in_hand->word);
        if (CALL(Effect_CanUseInHand, words, player, (uint32_t)index) == 0)
            return 0;
        if (CALL_CDECL(request->wants, words, 0) == 0)
            return 0;

        PickCard(card, in_hand);
        PickIndex(index);
        PickSpot(side | PLACE_HAND << 1);
        PickAction();
        return 1;
    }
}

/* moves Cpu_SubStep on to the next step. The low byte is xored through a whole-word write, so a step of
 * 0xff wraps to 0x00 without touching the byte above it */
static void Cpu_NextSubStep(void) {
    uint32_t step = Cpu_SubStep;
    uint32_t flip = (uint8_t)(step ^ (uint8_t)(step + 1));
    GAME_VAR(uint16_t, ADDR(Cpu_SubStep)) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Cpu_SubStep)) ^ flip);
}

/* what the computer plays before anything else in its main phase: a fixed list of cards to set up,
 * then Thunder Dragon out of its hand, then monsters that can special summon themselves */
GAME_FN(0x5b62f0, CDECLCALL, uint32_t, Cpu_StepPlayFirst, (void)) {
    uint32_t state = Cpu_SubStep;
    uint32_t player = Duel_Phase & 1u;

    if (state == 0) {
        /* the 8-byte entries of the list between Cpu_PlayFirst and Cpu_PlayMain */
        uint32_t entry = ADDR(Cpu_PlayFirst);
        do {
            if (CALL(Cpu_TryPlay, player, entry) != 0)
                return 0;
            entry += 8;
        } while ((int32_t)entry < ADDR(Cpu_PlayMain));
        Cpu_NextSubStep();
    } else if (state == 1) {
        goto thunder_dragon;
    } else if (state == 2) {
        goto special_summons;
    } else {
        return 1;
    }

thunder_dragon:
    {
        uint32_t id = CALL(Card_FromKind, KIND_THUNDER_DRAGON) & 0xffff;
        if (CALL(Player_CanPayChainEnergy, player, id) == 0)
            goto thunder_dragon_fail;
        if (CALL(Hand_CountKind, player, KIND_THUNDER_DRAGON) == 0)
            goto thunder_dragon_fail;
        if ((int32_t)CALL(Selection_Build, player, KIND_THUNDER_DRAGON, 0) <= 0)
            goto thunder_dragon_fail;
        {
            uint32_t index = CALL(Hand_FindKind, player, KIND_THUNDER_DRAGON);
            uint32_t card, serial, effect;
            Trigger_Count |= 0x80;      /* bit 7: nobody may answer this */
            CALL(Player_PayChainEnergy, player);
            CALL(Hand_Use, player, index);
            card = ((uint32_t *)ADDR(Player_Hand))[index + 0x351 * player];  /* 0x351 words: one player's block */
            serial = ((card >> 24) & 0x7f) * 2 + ((card >> 12) & 1);
            effect = (CALL(Card_FromKind, KIND_THUNDER_DRAGON) & 0xffff) | (player << 31) | 0x4e0000;
            CALL(Effect_QueueAlways, effect, serial);
            GAME_VAR(uint16_t, ADDR(Cpu_SubStep)) &= 0xff00;    /* this step never runs again */
            return 0;
        }
    }
thunder_dragon_fail:
    Cpu_NextSubStep();

special_summons:
    {
        uint32_t base = player * 0xd44;
        uint32_t count = *(uint8_t *)(ADDR(Player_HandCount) + base);
        for (uint32_t i = 0; i < count; i++) {
            uint32_t card_id = ((uint32_t *)(ADDR(Player_Hand) + base))[i] & 0xfff;
            uint32_t kind = CALL(Card_Kind, card_id) & 0xffff;
            int match = 0;
            if (kind <= KIND_THE_FIEND_MEGACYBER) {
                if (kind == KIND_THE_FIEND_MEGACYBER
                    || kind == KIND_LA_JINN_THE_MYSTICAL_GENIE_OF_THE_LAMP
                    || kind == KIND_VALKYRION_THE_MAGNA_WARRIOR)
                    match = 1;
            } else {
                if (kind >= KIND_DARK_NECROFEAR && kind <= KIND_TEMPEST_DRAGON_RULER_OF_STORMS)
                    match = 1;
                else if (kind == KIND_GILASAURUS && CALL(Grave_CountMonsters, 1 - player) == 0)
                    match = 1;
            }
            if (match) {
                uint32_t action = CALL(Summon_CheckSpecial, player, card_id);
                if (action != 0) {
                    uint32_t defense, card, serial, old_serial, old_index, old_place, old_state, picked;
                    /* bit 0x400 clear: defense position, bit 0x800 clear: attack position, both: ask */
                    if ((action & 0x400) == 0)
                        defense = 1;
                    else if ((action & 0x800) == 0)
                        defense = 0;
                    else
                        defense = CALL(Cpu_PickSummonPosition, player, card_id, 1, 0);
                    Menu_Cursor &= 0x00ff;      /* forget how far a previous action had got */
                    Menu_Card = (uint16_t)card_id;
                    card = ((uint32_t *)ADDR(Player_Hand))[i + 0x351 * player];
                    serial = ((card >> 24) & 0x7f) * 2 + ((card >> 12) & 1);
                    old_serial = GAME_VAR(uint8_t, ADDR(Menu_Serial));
                    Menu_Serial ^= (uint16_t)((serial ^ old_serial) & 0xff);
                    old_index = GAME_VAR(uint8_t, ADDR(Menu_Index));
                    Menu_Index ^= (uint16_t)((old_index ^ (i & 0xff)) & 0xff);
                    old_place = Menu_Place;
                    Menu_Place = (uint16_t)(((player | PLACE_HAND << 1) << 8) | (old_place & 0xff));
                    old_state = Menu_State;
                    picked = ((defense != 0) ? 1u : 0u) + 10u;  /* MENU_SUMMON_ITSELF_DEFENSE or MENU_SUMMON_ITSELF */
                    picked &= 0xf;
                    picked <<= 3;
                    picked |= (old_state & 0xff87);
                    picked |= 6;                /* picked, on the table */
                    Menu_State = (uint16_t)picked;
                    return 0;
                }
            }
        }
        Cpu_NextSubStep();
        return 1;
    }
}

/* goes through the plays the computer saves for just before the battle phase */
GAME_FN(0x5b6630, CDECLCALL, uint32_t, Cpu_PlayBeforeBattle, (uint32_t player)) {
    uint8_t *entry = (uint8_t *)ADDR(Cpu_PlayMain);
    while (entry < (uint8_t *)ADDR(Cpu_PlayInBattle)) {
        if (CALL(Cpu_TryPlay, player, entry) != 0) return 1;
        entry += 8;
    }
    return 0;
}

/* goes through the plays the computer saves for the battle phase itself */
GAME_FN(0x5b6660, CDECLCALL, uint32_t, Cpu_PlayLimiterRemoval, (uint32_t player)) {
    uint8_t *entry = (uint8_t *)ADDR(Cpu_PlayInBattle);
    while (entry < (uint8_t *)ADDR(Cpu_MonsterEffects)) {
        if (CALL(Cpu_TryPlay, player, entry) != 0) return 1;
        entry += 8;
    }
    return 0;
}

/* monster effects and flips */
GAME_FN(0x5b6690, CDECLCALL, uint32_t, Cpu_UseMonsters, (uint32_t p)) {
    uint32_t a;
    uint32_t i;
    uint32_t off;
    uint16_t *ptr;

    for (a = ADDR(Cpu_MonsterEffects); (int32_t)a < ADDR(Cpu_PlayLast); a += 8) {
        if (CALL(Cpu_TryPlay, p, a) != 0) {
            return 1;
        }
    }
    off = (p & 1) * 0xd44;
    ptr = (uint16_t *)(ADDR(Place_Flags) + off);
    i = 0;
    for (;;) {
        uint32_t cid = (*(uint32_t *)((uint8_t *)ptr - 6)) & 0xfff;
        if (CALL(Monster_CanChangePosition, p, i) != 0) {
            if (((*ptr & 2) == 0) && CALL(Player_CanNormalSummon, p) != 0) {
                uint32_t b = 0;
                uint32_t id = CALL(Card_Kind, cid) & 0xffff;
                int mode = 0; /* 0 none, 1 =67f5, 2 =6813, 3 =6843, 4 =6961 */
                if (id <= 0x259) {
                    if (id == 0x259) mode = 1;
                    else if (id > 0x21c) {
                        if (id == 0x231) mode = 4;
                        else if (id == 0x249) mode = 3;
                        else if (id == 0x24e) {
                            b = (*(uint8_t *)(ADDR(Player_HandCount) + off) < 5);
                        }
                    } else if (id == 0x21c) mode = 1;
                    else if (id == 0x53 || id == 0xdf) {
                        uint32_t o = 1 - p;
                        int32_t x = (int32_t)CALL(Field_CountSetReady, o, 0);
                        int32_t y = (int32_t)CALL(Field_CountFaceUpSpells, o);
                        b = ((int32_t)(x + y) > 0);
                    } else if (id == 0x1f4) mode = 1;
                } else if (id <= 0x48b) {
                    if (id == 0x48b) mode = 2;
                    else if (id == 0x280) mode = 1;
                    else if (id == 0x2fa) mode = 4;
                    else if (id == 0x452) mode = 2;
                } else if (id == 0x4e7) {
                    b = ((int32_t)CALL(Field_CountRace, 1 - p, 7) > 0);
                } else if (id == 0x53a) {
                    uint32_t *q = (uint32_t *)(ADDR(Place_Card) + (((uint32_t)-1 - p) & 1) * 0xd44);
                    int n;
                    for (n = 5; n != 0; n--) {
                        if (((*q & 0xfff) != 0) && ((*((uint8_t *)q + 6) & 2) != 0)) {
                            uint32_t r = CALL(Card_Level, (uint32_t)(*(uint16_t *)q & 0xfff));
                            if ((uint16_t)r == 4) b = 1;
                        }
                        q = (uint32_t *)((uint8_t *)q + 0x90);
                    }
                } else if (id == 0x5f1) mode = 3;

                if (mode == 1) {
                    b = ((int32_t)CALL(Field_CountMonsters, 1 - p) > 0);
                } else if (mode == 2) {
                    b = ((int32_t)CALL(Cpu_CompareFields, p) < 0);
                } else if (mode == 3) {
                    b = ((int32_t)CALL(Field_CountSpells, 1 - p, 0, 0, 1) > 1);
                } else if (mode == 4) {
                    b = 1;
                }
                if (b) {
                    CALL(Summon_Flip, p, i);
                    return 1;
                }
            }
            {
                uint16_t f = *ptr;
                if ((f & 2) && (f & 1)) {
                    uint32_t r = CALL(Card_Kind, cid);
                    if ((uint16_t)r == 0x5e && CALL(Field_CountMonsters, 1 - p) != 0) {
                        CALL(Monster_SwitchPosition, p, i, 0, 0, 1);
                        return 1;
                    }
                }
            }
            {
                uint16_t f = *ptr;
                if ((f & 2) && !(f & 1)) {
                    uint32_t r = CALL(Card_Kind, cid);
                    if ((uint16_t)r == 0x77 && CALL(Field_CountMonsters, 1 - p) != 0) {
                        CALL(Monster_SwitchPosition, p, i, 0, 0, 1);
                        return 1;
                    }
                }
            }
        }
        ptr = (uint16_t *)((uint8_t *)ptr + 0x90);
        i++;
        if ((int32_t)i > 4) return 0;
    }
}

/* plays the computer's queued requests, then looks in the hand for a toon monster to special summon
 * or a spell or trap to set */
GAME_FN(0x5b69d0, CDECLCALL, uint32_t, Cpu_StepSetCards, (void))
{
    uint32_t player = DUEL.phase.player;
    uint8_t state = CPU_PLAN.substep;

    if (state == 0) {
        for (uint32_t p = ADDR(Cpu_PlayLast); p < ADDR(Menu_ActionOrder); p += 8u) {
            if (CALL(Cpu_TryPlay, player, p) != 0) {
                return 0;
            }
        }
        CPU_PLAN.substep++;
    } else if (state == 2) {
        /* the toon monsters that can special summon themselves */
        uint32_t count = PLAYERS[player].hand_count;
        if (count != 0) {
            for (uint32_t i = 0;;) {
                uint32_t card;
                uint32_t kind;
                uint32_t flag;
                int summon;

                card = PLAYERS[player].hand[i].id;
                kind = CALL(Card_Kind, card) & 0xffffu;
                flag = 0;
                summon = 0;

                if (kind >= KIND_TOON_DARK_MAGICIAN_GIRL && (kind <= KIND_TOON_SUMMONED_SKULL
                    || kind == KIND_BLUE_EYES_TOON_DRAGON)) {
                    if (CALL(Cpu_HasTributesFor, player, card, 1u) != 0) {
                        uint32_t check = CALL(Summon_CheckSpecial, player, card);
                        if (check != 0) {
                            if ((check & 0x400u) == 0) {
                                flag = 1;
                            } else if ((check & 0x800u) == 0) {
                                flag = 0;
                            } else {
                                flag = CALL(Cpu_PickSummonPosition, player, card, 1u, 0u);
                            }
                            summon = 1;
                        }
                    }
                }

                if (summon) {
                    Menu_Cursor &= 0x00ffu;   /* do_step = 0 */
                    DUEL.menu.card = card;

                    uint32_t serial = Card_Serial(PLAYERS[player].hand[i].word) & 0xffu;
                    Menu_Serial = (uint16_t)((Menu_Serial & 0xff00u) | serial);

                    uint16_t old_index = Menu_Index;
                    Menu_Place = (uint16_t)(DUEL.menu.picks | (player | PLACE_HAND << 1) << 8);
                    Menu_Index = (uint16_t)((old_index & 0xff00u) | (i & 0xffu));

                    /* picked, on the table */
                    Menu_State = (uint16_t)((Menu_State & 0xff87u)
                        | (flag != 0 ? MENU_SUMMON_ITSELF_DEFENSE : MENU_SUMMON_ITSELF) << 3 | 6u);

                    return 0;
                }

                i++;
                count = PLAYERS[player].hand_count;
                if ((int32_t)i >= (int32_t)count) {
                    break;
                }
            }
        }
        CPU_PLAN.substep++;
        return 1;
    } else if (state != 1) {
        return 1;
    }

    /* step 1, also right after step 0: set a spell or trap from the hand */
    {
        uint32_t next = Cpu_MainStep >> 8;
        uint32_t count = PLAYERS[player].hand_count;

        if (next < count) {
            for (;;) {
                uint32_t card;
                uint32_t w;
                uint16_t nw;

                next = (uint32_t)(Cpu_MainStep >> 8);
                card = PLAYERS[player].hand[next].id;

                if (CALL(Player_CanPayChainEnergy, player, card) != 0 &&
                    CALL(Cpu_HasRoomForSpell, player, card) != 0 &&
                    CALL(Card_IsUnplayable, card) == 0) {
                    uint32_t flag;
                    uint32_t kind;
                    int set_it;

                    flag = 0;
                    uint32_t type = CALL(Card_Type, card) & 0xffffu;
                    if (type == TYPE_TRAP) {
                        flag = 1;
                    } else if (type == TYPE_SPELL) {
                        if ((CALL(Card_SpellIcon, card) & 0xffffu) == 5u) {
                            flag = 1;
                        } else if (CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE) != 0) {
                            flag = 1;
                        }
                    }

                    uint32_t at = Cpu_MainStep >> 8;
                    if (PLAYERS[player].hand[at].owner != player)
                        flag = 0;

                    kind = CALL(Card_Kind, card) & 0xffffu;
                    set_it = 0;
                    if (kind == KIND_BLACK_PENDANT) {
                        set_it = 1;
                    } else if (kind == KIND_SEBEKS_BLESSING) {
                        set_it = 0;
                    } else if (flag != 0) {
                        set_it = 1;
                    }

                    if (set_it) {
                        Menu_Cursor &= 0x00ffu;   /* do_step = 0 */
                        DUEL.menu.card = card;

                        uint32_t picked = Cpu_MainStep >> 8;
                        uint32_t serial = Card_Serial(PLAYERS[player].hand[picked].word) & 0xffu;
                        Menu_Serial = (uint16_t)((Menu_Serial & 0xff00u) | serial);

                        uint32_t menu_state = Menu_State;
                        uint8_t picks = DUEL.menu.picks;
                        uint8_t zone = DUEL.menu.zone;

                        Menu_Place = (uint16_t)(picks | (player | PLACE_HAND << 1) << 8);
                        Menu_Index = (uint16_t)(zone << 8 | (picked & 0xffu));
                        /* MENU_SET, picked, on the table */
                        Menu_State = (uint16_t)((menu_state & 0xffa7u) | (MENU_SET << 3 | 6u));

                        return 0;
                    }
                }

                w = (uint32_t)Cpu_MainStep;
                nw = (uint16_t)(((w & 0xff00u) + 0x0100u) ^ (w & 0x00ffu));
                Cpu_MainStep = nw;
                next = (uint32_t)(nw >> 8);
                count = PLAYERS[player].hand_count;
                if (next >= count) {
                    break;
                }
            }
        }

        CPU_PLAN.substep++;
        return 0;
    }
}

GAME_FN(0x5b6e10, CDECLCALL, uint32_t, Cpu_StepShowMain, (void)) {
    uint16_t v = GAME_VAR(uint16_t, ADDR(Duel_Phase));
    uint16_t event = (uint16_t)((uint16_t)(v << 15) | 0x52);
    (void)CALL(Event_Post, (uint32_t)event, 0, 0, 0);
    return 1;
}

/* whether the computer would turn this set monster face up for its flip effect */
GAME_FN(0x5b6e40, CDECLCALL, uint32_t, Cpu_WantsFlip, (uint32_t place))
{
    uint32_t player = Duel_Phase & 1;
    if (CALL(Monster_CanChangePosition, player, place) == 0)
        return 0;

    player = Duel_Phase & 1;
    if (CALL(Player_CanNormalSummon, player) == 0)
        return 0;

    player = Duel_Phase & 1;
    uint32_t offset = place * 0x90u + player * 0xd44u;
    uint8_t *table = (uint8_t *)ADDR(Place_Card);
    uint32_t card = *(uint32_t *)(table + offset) & 0xfffu;
    if (*(uint8_t *)(table + offset + 6) & 2)
        return 0;

    if (CALL(Card_HasFlipEffect, card, 0) == 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, card) & 0xffffu;

    if (kind == KIND_MORPHING_JAR) {
        player = Duel_Phase & 1;
        if (*(uint8_t *)(ADDR(Player_HandCount) + player * 0xd44u) <= 5)
            return 1;
        return 0;
    }

    if (kind > KIND_MORPHING_JAR) {
        if (kind > KIND_CYBER_JAR) {
            if (kind != KIND_MORPHING_JAR_2)
                return 1;
            goto field_compare;
        }
        if (kind == KIND_CYBER_JAR)
            goto field_compare;
        if (kind != KIND_PENGUIN_SOLDIER && kind != KIND_MUTANT_MINDMASTER)
            return 1;
        goto count_monsters;
    }

    if (kind > KIND_OLD_VINDICTIVE_MAGICIAN) {
        if (kind == KIND_EVILSWARM_HRAESVELG)
            goto count_monsters;
        if (kind != KIND_TIGER_DRAGON)
            return 1;
        player = (~Duel_Phase) & 1;
        if ((int32_t)CALL(Field_CountSpells, player, 0, 0, 1) >= 2)
            return 1;
        return 0;
    }

    if (kind == KIND_OLD_VINDICTIVE_MAGICIAN)
        goto count_monsters;

    if (kind != KIND_TOY_MAGICIAN && kind != KIND_TRAP_MASTER)
        return 1;

    player = (~Duel_Phase) & 1;
    uint32_t ready = CALL(Field_CountSetReady, player, 0);
    player = (~Duel_Phase) & 1;
    uint32_t face_up = CALL(Field_CountFaceUpSpells, player);
    if (ready + face_up != 0)
        return 1;
    return 0;

count_monsters:
    player = (~Duel_Phase) & 1;
    if (CALL(Field_CountMonsters, player) != 0)
        return 1;
    return 0;

field_compare:
    player = Duel_Phase & 1;
    if ((int32_t)CALL(Cpu_CompareFields, player) >= 0)
        return 0;
    return 1;
}

/* Summons the hand card, paying tributes for high-level monsters. Returns 0 if a flip was done instead. */
GAME_FN(0x5b6ff0, CDECLCALL, uint32_t, Cpu_Summon, (uint32_t player, uint32_t hand_index, uint32_t set_only)) {
    /* the card's kind from the player's hand; 849 * 4 = sizeof(Player) */
    uint32_t kind = FIELD(uint16_t, (void *)ADDR(Player_Hand), (hand_index + (player & 1) * 849) * 4) & 0xfff;

    if (CALL(Player_CanNormalSummon, player) == 0)
        set_only = 1;

    uint32_t level = CALL(Card_Level, kind) & 0xffff;
    if (level == 0)
        return 1;

    if (level <= 4) {
        uint32_t zone = CALL(Field_FindFreeZone, player);
        CALL(Summon_FromHand, player, hand_index, zone, 0, (uint32_t)(set_only == 0));
        CALL(Player_ChangeFlag, player, PLAYER_FLAG_NORMAL_SUMMONED, 1);
        return 1;
    }

    if (level <= 6) {
        uint32_t tribute = CALL(Cpu_PickTributeFor, player, 0xffffffff, kind, 0);
        if (tribute == 0xffffffff)
            return 1;
        uint32_t tribute_player = tribute & 0xff;
        uint32_t tribute_zone = (tribute >> 8) & 0xff;
        uint32_t zone;

        if (tribute_player == player) {
            if (CALL(Cpu_WantsFlip, tribute_zone) != 0) {
                CALL(Summon_Flip, player, tribute_zone);
                return 0;
            }
            if (CALL(Zone_IsUsable, player, tribute_zone) != 0)
                zone = tribute_zone;
            else
                zone = CALL(Field_FindFreeZone, player);
        } else {
            zone = CALL(Field_FindFreeZone, player);
        }
        if ((int32_t)zone < 0)
            return 1;

        uint32_t tributes = (tribute_zone | (tribute_player << 4)) | 0x80;
        CALL(Summon_FromHand, player, hand_index, zone, tributes, (uint32_t)(set_only == 0));
        CALL(Player_ChangeFlag, player, PLAYER_FLAG_NORMAL_SUMMONED, 1);
        return 1;
    }

    /* level 7 or more: two tributes */
    uint32_t tribute1 = CALL(Cpu_PickTributeFor, player, 0xffffffff, kind, 0);
    uint32_t tribute2 = CALL(Cpu_PickTributeFor, player, tribute1, kind, 0);
    if (tribute1 == 0xffffffff || tribute2 == 0xffffffff)
        return 1;

    uint32_t t1_player = tribute1 & 0xff;
    uint32_t t1_zone = (tribute1 >> 8) & 0xff;
    uint32_t t2_player = tribute2 & 0xff;
    uint32_t t2_zone = (tribute2 >> 8) & 0xff;

    if (t1_player == player && CALL(Cpu_WantsFlip, t1_zone) != 0) {
        CALL(Summon_Flip, t1_player, t1_zone);
        return 0;
    }
    if (t2_player == player && CALL(Cpu_WantsFlip, t2_zone) != 0) {
        CALL(Summon_Flip, t2_player, t2_zone);
        return 0;
    }

    int found = 0;
    uint32_t zone = t1_player;
    if (t1_player == player) {
        zone = t1_zone;
        if (CALL(Zone_IsUsable, player, zone) != 0)
            found = 1;
    }
    if (!found) {
        if (t2_player == player) {
            zone = t2_zone;
            if (CALL(Zone_IsUsable, player, zone) != 0)
                found = 1;
        }
        if (!found)
            zone = CALL(Field_FindFreeZone, player);
    }
    if ((int32_t)zone < 0)
        return 1;

    uint32_t t2_byte = (uint8_t)(((uint8_t)(t2_player | 0xf8) << 4) | t2_zone);
    uint32_t t1_byte = (uint8_t)((uint8_t)(t1_player | 0xf8) << 4);
    uint32_t tributes = (t2_byte << 8) | t1_byte | t1_zone;

    CALL(Summon_FromHand, player, hand_index, zone, tributes, (uint32_t)(set_only == 0));
    CALL(Player_ChangeFlag, player, PLAYER_FLAG_NORMAL_SUMMONED, 1);
    return 1;
}

#define NEXT_IS(step) (CPU_PLAN.substep = (step))

static int may_summon(void)
{
    return CALL(Player_CanNormalSummon, TURN_OF) || CALL(Player_CanSetMonster, TURN_OF);
}

#define HAS_SUMMONED (GAME_VAR(uint32_t, ADDR(Player_State) + TURN_OF * SIDE) & 0x20000)

/* The computer's main phase: try to summon something useful, then use monsters and spells. */
GAME_FN(0x5b72a0, CDECLCALL, uint32_t, Cpu_StepMain, (void))
{
    int32_t pick;
    switch (CPU_PLAN.substep) {
    case 0:
        if (!Duel_Turn) return 1;
        if (HAS_SUMMONED || !CALL(Cpu_CanAffordChainEnergy, TURN_OF) || !may_summon()) break;
        if ((int)CALL(Field_CountActiveExcept, 1 - TURN_OF, KIND_SWORDS_OF_REVEALING_LIGHT, -1) > 0) break;
        if ((int)CALL(Cpu_PickCheapTribute, TURN_OF, -1, 1) >= 0)
            pick = CALL(Cpu_PickSummonToAttack, TURN_OF, 1);
        else
            pick = CALL(Cpu_ForecastBattles, TURN_OF) ? CALL(Cpu_PickSummonToAttack, TURN_OF, 0) : -1;
        if (pick == -1)
            pick = CALL(Cpu_PickSummonToAttack, TURN_OF, -1);
        if (pick >= 0 && !CALL(Cpu_Summon, TURN_OF, pick, 0)) return 0;
        break;
    case 1:
        if (CALL(Cpu_ForecastBattles, TURN_OF)) return 1;
        Cpu_MainStep &= 0xff;
        break;
    case 2:
        if (!CALL(Cpu_UseMonsters, TURN_OF)) break;
        NEXT_IS(0);
        return 0;
    case 3:
        if (!CALL(Cpu_PlayBeforeBattle, TURN_OF)) break;
        NEXT_IS(0);
        return 0;
    case 4:
        if (!CALL(Cpu_CanAffordChainEnergy, TURN_OF) || HAS_SUMMONED || !may_summon()) break;
        pick = CALL(Cpu_PickSummon, TURN_OF);
        if (pick < 0 || CALL(Cpu_PickSummonPosition, TURN_OF, ID(ADDR(Player_Hand) + TURN_OF * SIDE + pick * 4), 0, 0)) return 1;
        if (CALL(Cpu_Summon, TURN_OF, pick, 0)) NEXT_IS(1);
        return 0;
    default: return 1;
    }
    CPU_PLAN.substep++;
    return 0;
}

GAME_FN(0x5b75a0, CDECLCALL, uint32_t, Cpu_StepSummon, (void)) {
    uint32_t side;
    int32_t idx;
    uint32_t entry, r;
    uint8_t *row;

    if (Cpu_SubStep != 0) {
        return 1;
    }

    side = Duel_Phase & 1;
    if (CALL(Cpu_CanAffordChainEnergy, side) != 0) {
        side = Duel_Phase & 1;
        row = (uint8_t *)(uintptr_t)(ADDR(Player_State) + side * 0xd44);
        if ((FIELD(uint32_t, row, 0) & 0x20000) == 0) {
            if (CALL(Player_CanNormalSummon, side) != 0 ||
                CALL(Player_CanSetMonster, Duel_Phase & 1) != 0) {
                idx = (int32_t)CALL(Cpu_PickSummon, Duel_Phase & 1);
                if (idx < 0) {
                    Cpu_SubStep = (uint8_t)(Cpu_SubStep + 1);
                    return 0;
                }
                side = Duel_Phase & 1;
                row = (uint8_t *)(uintptr_t)(ADDR(Player_State) + side * 0xd44);
                entry = FIELD(uint32_t, row, 4 + idx * 4) & 0xfff;
                r = CALL(Cpu_PickSummonPosition, side, entry, 0, 0);
                if (CALL(Cpu_Summon, Duel_Phase & 1, (uint32_t)idx, r) == 0) {
                    return 0;
                }
            }
        }
    }
    Cpu_SubStep = (uint8_t)(Cpu_SubStep + 1);
    return 0;
}

/* counts Cpu_SubStep up by one; the word read and written also covers the byte above it, which comes back unchanged */
static void Advance_SubStep(uint32_t state) {
    uint32_t step = ((state + 1) ^ state) & 0xff;
    uint16_t word = GAME_VAR(uint16_t, ADDR(Cpu_SubStep));
    GAME_VAR(uint16_t, ADDR(Cpu_SubStep)) = (uint16_t)(word ^ (uint16_t)step);
}

/* the computer's step before the battle phase: use monster effects, then turn the monsters it wants to turn */
GAME_FN(0x5b76c0, CDECLCALL, uint32_t, Cpu_StepPrepareBattle, (void)) {
    uint8_t state = Cpu_SubStep;

    switch (state) {
    case 0:
        if (CALL(Cpu_UseMonsters, Duel_Phase & 1) == 0) {
            uint32_t current = Cpu_SubStep;
            Cpu_MainStep = (uint16_t)(Cpu_MainStep & 0x00ffu);  /* scan the positions from the start again */
            Advance_SubStep(current);
        }
        return 0;
    case 1:
        if ((Cpu_MainStep & 0xff00u) <= 0x400u) {
            for (;;) {
                uint32_t word = Cpu_MainStep;
                uint32_t place = (word >> 8) & 0xff;
                if (CALL(Cpu_SetPosition, Duel_Phase & 1, place, 0) != 0)
                    return 0;
                word = Cpu_MainStep;
                Cpu_MainStep = (uint16_t)(((word & 0xff00u) + 0x100u) ^ (word & 0xffu));
                if ((Cpu_MainStep & 0xff00u) > 0x400u)
                    break;
            }
            Advance_SubStep(Cpu_SubStep);
        } else {
            Advance_SubStep(state);
        }
        return 0;
    case 2:
        if (CALL(Cpu_UseMonsters, Duel_Phase & 1) == 0)
            Advance_SubStep(Cpu_SubStep);
        return 0;
    }
    return 1;
}

GAME_FN(0x5b77f0, CDECLCALL, uint32_t, Cpu_SetPosition, (uint32_t p1, uint32_t p2, int32_t p3)) {
    int32_t st;
    uint32_t pl;
    uint16_t flags;

    if (p3 == 0) {
        CALL(Cpu_ForecastBattles, (uint32_t)(Duel_Phase & 1));
        {
            uint16_t v = (uint16_t)GAME_VAR(uint32_t, ADDR(Cpu_WillAttack));
            uint32_t bit = ((uint32_t)v >> (p2 & 31)) & 1;
            st = (int32_t)(bit != 0) - 1;
        }
    } else {
        st = (int32_t)CALL(Cpu_PickPosition, p1, p2);
    }

    if (CALL(Monster_CanChangePosition, p1, p2) == 0)
        return 0;

    if (st == 0) {
        pl = GAME_VAR(uint32_t, ADDR(Duel_Phase)) & 1;
        flags = GAME_VAR(uint16_t, ADDR(Place_Flags) + p2 * 0x90 + pl * 0xd44);
        if (flags & 2) {
            if (!(flags & 1))
                return 0;
        } else {
            uint32_t r;
            if (CALL(Player_CanNormalSummon, pl) == 0)
                return 0;
            pl = Duel_Phase & 1;
            r = GAME_VAR(uint16_t, ADDR(Place_Card) + p2 * 0x90 + pl * 0xd44) & 0xfff;
            if (CALL(Card_IsToon, r) != 0) {
                if (CALL(Player_CanSpecialSummon, (uint32_t)(Duel_Phase & 1)) == 0)
                    return 0;
                if (CALL(Player_HasToonWorld, (uint32_t)(Duel_Phase & 1)) == 0)
                    return 0;
            }
            CALL(Summon_Flip, (uint32_t)(Duel_Phase & 1), p2);
            return 1;
        }
    } else if (st == 1) {
        pl = GAME_VAR(uint32_t, ADDR(Duel_Phase)) & 1;
        if (GAME_VAR(uint8_t, ADDR(Place_Flags) + p2 * 0x90 + pl * 0xd44) & 1)
            return 0;
    } else {
        return 0;
    }

    CALL(Monster_SwitchPosition, pl, p2, 0, 0, 1);
    return 1;
}

GAME_FN(0x5b7960, CDECLCALL, uint32_t, Cpu_StepPositions, (void))
{
    uint8_t step = Cpu_SubStep;
    if (step > 1) return 1;
    if (!step) { if (CALL(Cpu_UseMonsters, Duel_Phase & 1)) return 0; Cpu_PlaceStep = 0; } else for (; Cpu_PlaceStep <= 4; Cpu_PlaceStep++) if (CALL(Cpu_SetPosition, Duel_Phase & 1, Cpu_PlaceStep, 1)) return 0;
    Cpu_SubStep++;
    return 0;
}

GAME_FN(0x5b7a50, CDECLCALL, uint32_t, Cpu_StepBattle, (void)) {
    uint8_t state = Cpu_SubStep;

    if (state == 0) {
        uint32_t sel = Duel_Phase & 1;
        GAME_VAR(uint16_t, ADDR(Player_Attacked) + sel * 0xd44) = 0;
        if (CALL(Player_CanBattle, Duel_Phase & 1) == 0)
            return 1;
        if (CALL(Cpu_PickAttacker, Duel_Phase & 1) == 0)
            return 1;
        if (CALL(Cpu_PlayLimiterRemoval, Duel_Phase & 1) != 0)
            return 0;
        GAME_VAR(uint16_t, ADDR(Duel_Phase)) &= 0xff;
        Duel_PhaseStep &= 0xff00;
    } else if (state == 1) {
        if (CALL(Battle_Run, Duel_Phase & 1) == 0)
            return 0;
    } else if (state == 2) {
        uint16_t w = GAME_VAR(uint16_t, ADDR(Duel_Phase));
        uint16_t ax = (uint16_t)(w << 15);
        ax |= 0x54;
        CALL(Event_Post, (uint32_t)ax, 0, 0, 0);
        return 1;
    } else {
        return 0;
    }

    {
        uint32_t al = Cpu_SubStep;
        uint32_t dx = ((al + 1) ^ al) & 0xff;
        GAME_VAR(uint16_t, ADDR(Cpu_SubStep)) ^= (uint16_t)dx;
    }
    return 0;
}

/* Runs one step of the computer's main phase, the step functions come from Cpu_MainSteps */
GAME_FN(0x5b7b50, CDECLCALL, uint32_t, Cpu_RunMainPhase, (void)) {
    uint32_t state = DUEL.phase.player ? Player1_State : Player_State;

    if (state & (1 << PLAYER_FLAG_SKIP_TURN)) return 1;

    uint32_t fn = GAME_VAR(uint32_t, ADDR(Cpu_MainSteps) + 4 * CPU_PLAN.step);
    if (!fn) return 1;

    if (CALL_CDECL(fn)) {
        CPU_PLAN.substep = 0;
        CPU_PLAN.position_place = 0;
        CPU_PLAN.step++;
    }
    return 0;
}

/* runs one step of the computer's turn, the steps are the functions in Cpu_TurnSteps */
GAME_FN(0x5b7bd0, CDECLCALL, uint32_t, Cpu_RunTurn, (void)) {
    if (!DUEL.turn_step && !DUEL.turn_substep)
        CALL(MemZero, ADDR(Cpu_MainStep), sizeof(CpuPlan));

    uint32_t step = GAME_VAR(uint32_t, ADDR(Cpu_TurnSteps) + DUEL.turn_step * 4);
    if (!step) {
        DUEL.turn_step = 0;
        return 1;
    }
    if (CALL_CDECL(step))
        Duel_TurnStep = (uint8_t)(DUEL.turn_step + 1);
    return 0;
}
