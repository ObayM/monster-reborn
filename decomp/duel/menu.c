/* The menu of what can be done with a card */
#include "../cards.h"
#include "../types/cursor.h"

GAME_FN(0x59fd30, THISCALL, void, Menu_DoFlipSummon, (void *self)) {
    CALL(Summon_Flip, DUEL.menu.player, DUEL.menu.index);
    DUEL.menu.is_picked = 0;
}

/* the menu word with do_step one further */
#define CURSOR_WITH_NEXT_DO_STEP(menu) (((GAME_VAR(uint32_t, ADDR(Menu_Cursor)) & 0xff00) + 0x100) ^ (menu)->step)

/* does the menu's activate action: puts the card down first when it comes from the hand, then queues its effect */
GAME_FN(0x59fd60, CDECLCALL, void, Menu_DoActivate, (uint32_t use, uint32_t in_response, uint32_t can_data))
{
    Menu *menu = &DUEL.menu;

    switch (menu->do_step) {
    case 0: {
        uint32_t zone = CALL(Hand_ActivateSpell, menu->player, menu->index, use) & 0xff;
        uint32_t index = menu->index;
        uint32_t next = CURSOR_WITH_NEXT_DO_STEP(menu);
        Menu_Index = zone << 8 | index;     /* menu->zone */
        Menu_Cursor = next;
        return;
    }
    case 1:
        Menu_Cursor = CURSOR_WITH_NEXT_DO_STEP(menu);
        return;
    }

    if (use != 0) {
        uint32_t serial = menu->serial;
        uint32_t desc = (uint32_t)menu->player << 31 | (menu->zone & 0x1f) << 16 | menu->card;
        if (in_response != 0)
            CALL(Chain_AddInResponse, desc, serial, can_data, 1);
        else if (can_data != 0)
            CALL(Effect_QueueInResponse, desc, serial, 1);
        else
            CALL(Effect_QueueAlways, desc, serial);
    }
    menu->is_picked = 0;
}

GAME_FN(0x59ff00, CDECLCALL, void, Menu_DoSwitchPosition, (uint32_t action)) {
    uint16_t action16 = (uint16_t)action;
    if (action16 >= MENU_TO_DEFENSE && action16 <= MENU_TO_ATTACK) {
        CALL(Monster_SwitchPosition, DUEL.menu.player, DUEL.menu.index, 0, 0, 1);
    }
    DUEL.menu.is_picked = 0;
}

GAME_FN(0x59ff50, CDECLCALL, void, Menu_DoSearchCard, (uint32_t unused, uint32_t flag, uint32_t id)) {
    uint32_t found = CALL(EndPhase_FindSearchCard, unused, flag, id);
    if (found != 0) {
        CALL(Effect_Queue, found, 0, 0);
    }
    DUEL.menu.is_picked = 0;
}

GAME_FN(0x59ff90, CDECLCALL, uint32_t, EndPhase_FindSearchCard, (uint32_t unused, uint32_t flag, uint32_t id)) {
    uint8_t *entry = (uint8_t *)ADDR(EndPhase_SearchCards);
    for (int32_t i = 0; i < GAME_VAR(int32_t, ADDR(EndPhase_SearchCardCount)); i++, entry += 6) {
        if (id == (uint32_t)FIELD(uint16_t, entry, 2)) {
            uint32_t card = CALL(Card_FromKind, (uint32_t)FIELD(uint16_t, entry, 0));
            uint32_t key = (card & 0xffff) | (flag << 31) | 0x5f0000;
            if (CALL(Effect_CanQueue, key, 0, 0) != 0) {
                return key;
            }
        }
    }
    return 0;
}

GAME_FN(0x5a0010, CDECLCALL, uint32_t, Menu_CanViewPile, (uint32_t player, uint32_t place)) {
    uint32_t pile = place - PLACE_FUSION;
    if (pile > 3) {
        return pile & 0xffff0000u;
    }
    if (place == PLACE_GRAVE || place == PLACE_BANISHED) {
        return 0x1000;
    }
    if (place == PLACE_DECK) {
        if (CALL(Duel_CanViewAll) == 0) {
            return 0;
        }
    }
    uint32_t other = !SEATS.viewer;
    uint32_t r = player;
    if (player == other) {
        r = CALL(Duel_CanViewAll);
        if (r == 0) {
            return 0;
        }
    }
    return (r & 0xffff0000u) | 0x1000;
}

GAME_FN(0x5a0070, CDECLCALL, uint32_t, Menu_CanUsePile, (uint32_t unused, uint32_t flag, uint32_t id)) {
    uint32_t found = CALL(EndPhase_FindSearchCard, unused, flag, id);
    return found != 0 ? 8 : 0;
}

GAME_FN(0x5a0090, CDECLCALL, void, Menu_Refresh, (void)) {
    if (CALL(Menu_FillForCursor) == 0) {
        DUEL.menu.is_open = 0;
        DUEL.menu.step = 0;
        DUEL.menu.actions = 0;
    }
}

/* Fills the menu with what can be done to the card under the cursor, and opens it if there is anything */
GAME_FN(0x5a00c0, CDECLCALL, uint32_t, Menu_FillForCursor, (void)) {
    uint32_t place = Cursor_Place;
    uint16_t card = (uint16_t)CALL(Cursor_GetCard);
    if (place > PLACE_BANISHED) return 0;
    if (place == PLACE_MONSTER || place == PLACE_SPELL || place == PLACE_FIELD || place == PLACE_HAND) {
        if (card == 0) return 0;
    } else if (place < PLACE_FUSION) {
        return 0;
    }
    Menu_Cursor &= 0xff00;
    uint16_t actions = (uint16_t)CALL(Menu_ActionsAtCursor);
    uint8_t state = GAME_VAR(uint8_t, ADDR(Menu_State));
    uint32_t open = ((actions != 0) ? 1u : 0u) ^ state;
    Menu_Actions = actions;
    open &= 1;
    Menu_State ^= (uint16_t)open;
    return GAME_VAR(uint32_t, ADDR(Menu_State)) & 1;
}

GAME_FN(0x5a0140, CDECLCALL, uint32_t, Menu_ActionsAtCursor, (void)) {
    return CALL(Menu_ActionsForCard, CALL(Cursor_GetCard));
}

/* what may be done with the card under the cursor */
GAME_FN(0x5a0150, CDECLCALL, uint32_t, Menu_ActionsForCard, (uint32_t card)) {
    uint32_t mode = Cursor_Place;
    if (mode > 0xf) {
        return mode & 0xffff0000u;
    }
    switch (mode) {
    case PLACE_MONSTER:
        if ((uint16_t)card == 0) return card;
        return CALL(Monster_GetActions, card, Cursor_Player, Cursor_Index);
    case PLACE_SPELL:
        if ((uint16_t)card == 0) return card;
        return CALL(Spell_GetActions, card, Cursor_Player, Cursor_Index);
    case PLACE_FIELD:
        if ((uint16_t)card == 0) return card;
        return CALL(Spell_GetActions, card, Cursor_Player, 5);
    case PLACE_HAND:
        if ((uint16_t)card == 0) return card;
        return CALL(Hand_GetActions, card, Cursor_Player, Cursor_Index);
    case PLACE_FUSION:
    case PLACE_DECK:
    case PLACE_GRAVE:
    case PLACE_BANISHED: {
        uint32_t actions = CALL(Menu_CanViewPile, Cursor_Player, Cursor_Place);
        actions |= CALL(Menu_CanUsePile, 0, Cursor_Player, Cursor_Place);
        uint32_t extra = SEATS.viewer;
        if (Cursor_Player == extra && Cursor_Place == PLACE_DECK) {
            if ((uint16_t)actions != 0) {
                actions |= 0x100;
            } else {
                extra = CALL(Pick_IsConfirmed);
                if (extra != 0) actions |= 0x100;
            }
        }
        return (extra & 0xffff0000u) | (actions & 0xffffu);
    }
    default:
        return 0;
    }
}

/* what may be done with a hand card: 8 activate, 0x10 set, the others as in Monster_CheckSummon */
GAME_FN(0x5a02a0, CDECLCALL, uint32_t, Hand_GetActions, (uint32_t card, uint32_t player, uint32_t hand_index)) {
    uint32_t actions = 0;
    uint32_t id;
    uint32_t type;
    uint32_t phase;
    uint32_t hint;

    if (player == (uint32_t)((uint8_t)~Duel_Seats & 1)) {
        return 0;
    }
    id = card & 0xffff;
    if (CALL(Card_IsProhibited, id, 0xffffffff) != 0) {
        if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
            CALL(Hint_Set, 0x10);
        }
        return 0;
    }
    if (CALL(Player_CanPayChainEnergy, player, id) == 0) {
        if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
            CALL(Hint_Set, 0x17);
        }
        return 0;
    }
    phase = (Duel_Phase >> 1) & 7;
    if (phase == 3) {
        type = CALL(Card_Type, card) & 0xffff;
        if (type == TYPE_TRAP) {
            hint = 0xf;
        } else if (type == TYPE_SPELL) {
            if ((CALL(Card_SpellIcon, card) & 0xffff) == 5) goto L47a;
            hint = 5;
        } else {
            hint = 6;
        }
        CALL(Hint_Set, hint);
    } else if (phase == 2 || phase == 4) {
        type = CALL(Card_Type, card) & 0xffff;
        if (type == TYPE_TRAP) {
            if (CALL(Field_HasRoomForSpell, player, card) != 0) {
                actions = 0x10;
                goto L47a;
            }
            CALL(Hint_Set, 0xc);
        } else if (type == TYPE_SPELL) {
            if (CALL(Field_HasRoomForSpell, player, card) == 0) {
                CALL(Hint_Set, 0xc);
            } else {
                if (CALL(Hand_CanUseCard, player, hand_index, id) != 0) {
                    actions = 8;
                }
                actions |= 0x10;
                if (CALL(Card_IsUnplayable, id) != 0) {
                    actions &= 0xffef;
                }
            }
        } else {
            int hinted = 0;
            if (CALL(Card_IsSpecialSummonOnly, card) != 0) {
                hint = 0xd;
                hinted = 1;
            } else if ((GAME_VAR(uint32_t, ADDR(Player_State) + (player & 1) * 0xd44) & 0x20000) != 0) {
                hint = 2;
                hinted = 1;
            }
            if (hinted) {
                CALL(Hint_Set, hint);
                actions = CALL(Summon_CheckSpecial, player, card);
            } else {
                actions = CALL(Summon_CheckNormal, player, card);
                actions |= CALL(Summon_CheckSpecial, player, card);
            }
            if (CALL(Card_HasHandEffect, id) != 0) {
                if (CALL(Hand_CanUseCard, player, hand_index, id) != 0) {
                    actions |= 8;
                }
            }
        }
    }
L47a:
    if ((((Duel_Phase ^ Duel_Seats) & 1) == 0)
        && (CALL(Card_Type, card) & 0xffff) == TYPE_SPELL
        && (CALL(Card_SpellIcon, card) & 0xffff) == 5
        && CALL(Field_HasRoomForSpell, player, card) != 0
        && CALL(Hand_CanUseCard, player, hand_index, id) != 0) {
        actions |= 8;
    }
    if ((CALL(Card_Type, card) & 0xffff) == TYPE_SPELL && (actions & 8) != 0
        && CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE) != 0) {
        actions &= 0xfff7;
    }
    if (CALL(Card_IsMonster, card) == 0 && CALL(Player_HasMark, player, KIND_COLD_WAVE) != 0) {
        actions &= 0xffe7;
    }
    return actions & 0xffff;
}

/* 2 flip summon, 4 attack, 8 use its effect, 0x20 to defense position, 0x40 to attack position */
GAME_FN(0x5a0530, CDECLCALL, uint32_t, Monster_GetActions, (uint32_t card_word, uint32_t player, uint32_t place)) {
    uint32_t ret = 0;
    uint32_t side = player & 1;
    uint32_t off = place * 0x90 + side * 0xd44;

    if (player == (((uint8_t)~Duel_Seats) & 1)) {
        uint16_t buf[10];
        uint32_t card, serial;
        if (CALL(Card_IsMonster, card_word) == 0) return 0;
        if ((FIELD(uint8_t, ADDR(Place_Flags), off) & 2) == 0) return 0;
        if (CALL(Card_IsInSet, card_word & 0xffff) == 0) return 0;
        buf[0] = (uint16_t)card_word;
        buf[1] = 0; buf[2] = 0; buf[3] = 0; buf[4] = 0;
        buf[5] = 0; buf[6] = 0; buf[7] = 0; buf[8] = 0; buf[9] = 0;
        card = FIELD(uint32_t, ADDR(Place_Card), off);
        serial = ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
        buf[1] = (uint16_t)((player & 1) | ((0x2800 | (place & 0x1f)) << 1));
        buf[2] = (uint16_t)((serial << 5) & 0x1fe0);
        CALL(Hint_Set, 4);
        if (CALL(Effect_CanUseFaceUp, buf, 0) != 0) return 8;
        return 0;
    }

    switch ((Duel_Phase >> 1) & 7) {
    case PHASE_STANDBY: {
        uint32_t kind;
        if ((FIELD(uint8_t, ADDR(Place_Flags), off) & 2) == 0) return 0;
        kind = CALL(Card_Kind, card_word) & 0xffff;
        if (kind != KIND_BLAST_JUGGLER && kind != KIND_MILLA_THE_TEMPORAL_MAGICIAN) return 0;
        if (CALL(Place_CanUseFaceUp, player, place, card_word & 0xffff) != 0) return 8;
        return 0;
    }
    case PHASE_MAIN1:
    case PHASE_MAIN2: {
        uint32_t card = FIELD(uint32_t, ADDR(Place_Card), off);
        uint32_t serial = ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
        if (CALL(Card_IsProhibited, card_word & 0xffff, serial) != 0) {
            if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
                CALL(Hint_Set, 0x10);
            }
        } else if (CALL(Monster_CanChangePosition, player, place) != 0) {
            uint32_t flags = FIELD(uint16_t, ADDR(Place_Flags), off);
            if (flags & 2) {
                ret = (flags & 1) ? 0x40 : 0x20;
            } else {
                if ((flags & 1) == 0) ret = 0x20;
                if (CALL(Player_CanNormalSummon, player) != 0) {
                    ret |= 2;
                    if (CALL(Card_IsToon, card_word) != 0) {
                        if (CALL(Player_CanSpecialSummon, player) == 0 || CALL(Player_HasToonWorld, player) == 0) {
                            ret &= 0xfffd;
                        }
                    }
                }
            }
        }
        if ((FIELD(uint8_t, ADDR(Place_Flags), off) & 2) != 0) {
            if (CALL(Monster_CanUseEffect, card_word, player, place) != 0) {
                return ret | 8;
            }
        }
        return ret;
    }
    case PHASE_BATTLE: {
        uint32_t attacked = FIELD(uint16_t, ADDR(Player_Attacked), side * 0xd44);
        if (((1u << (place & 31)) & attacked) == 0) {
            CALL(Hint_Set, 7);
            if (CALL(Monster_CanAttack, player, place, 1) != 0) return 4;
        } else {
            CALL(Hint_Set, 8);
        }
        return 0;
    }
    }
    return 0;
}

GAME_FN(0x5a0800, CDECLCALL, uint32_t, Monster_CanUseEffect, (uint32_t p1, uint32_t p2, int32_t p3)) {
    uint16_t rec[10];
    uint32_t v;
    int i;

    if (CALL(Card_IsMonster, p1) == 0) return 0;
    if (CALL(Card_HasFieldEffect, p1 & 0xffff) == 0) return 0;

    for (i = 0; i < 10; i++) rec[i] = 0;
    rec[0] = (uint16_t)p1;
    rec[1] = (uint16_t)((p2 & 1) | ((((uint32_t)p3 & 0x1f) | 0x800) << 1));
    v = GAME_VAR(uint32_t, ADDR(Place_Card) + (uint32_t)(p3 * 0x24 + (int32_t)(p2 & 1) * 0x351) * 4);
    rec[2] = (uint16_t)((((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) << 5) & 0x1fe0;
    CALL(Hint_Set, 4);
    return CALL(Effect_CanUseFaceUp, (uint32_t)rec, 0);
}

/* builds the 20-byte message sent via Effect_CanUseFaceUp: an Effect for the lasting part of the card
 * lying in this place, by_other: the other player is the one turning it up */
static void BuildFaceUpMessage(uint8_t *message, uint32_t card, uint32_t side, int32_t row,
    uint32_t card_word, int by_other) {
    uint32_t i;
    uint16_t word2;
    for (i = 0; i < 20; i++) message[i] = 0;
    word2 = (uint16_t)((((uint32_t)(row + 5) << 1) & 0x3e) ^ ((side & 1) | (by_other ? 0x4000 : 0)));
    word2 |= 0x1000;                                /* part 1: the card's lasting effect */
    FIELD(uint16_t, message, 0) = (uint16_t)card;   /* Effect.id */
    FIELD(uint16_t, message, 2) = word2;            /* player, place, by_other */
    FIELD(uint16_t, message, 4) = (uint16_t)((((card_word >> 12) & 1) + ((card_word >> 24) & 0x7f) * 2) << 5);
}

/* which actions the menu offers for the spell or trap card in this spell row, bit 3 (8) is activating it */
GAME_FN(0x5a08f0, CDECLCALL, uint16_t, Spell_GetActions, (uint32_t card, uint32_t side, int32_t row)) {
    uint32_t result = 0;
    /* the card's place, reached as PLACE_OF(side, row + 5) */
    uint8_t *place = (uint8_t *)(ADDR(SpellPlace_Card) + (uint32_t)row * 0x90 + (side & 1) * 0xd44);
    uint32_t card_word = *(uint32_t *)place;
    uint8_t message[20];
    uint32_t r;

    if (GAME_VAR(int32_t, ADDR(Cursor_Place)) <= 10) {
        r = CALL(Card_IsProhibited, card & 0xffff, ((card_word >> 12) & 1) + ((card_word >> 24) & 0x7f) * 2);
        if (r != 0) {
            if (side == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
                CALL(Hint_Set, 0x10);
            }
            return 0;
        }
    }

    if (side == ((uint32_t)(uint8_t)~Duel_Seats & 1)) {
        if (CALL(Card_IsMonster, card) == 0 && (place[6] & 2) != 0 &&      /* face up */
            CALL(Card_IsInSet, card & 0xffff) != 0) {
            BuildFaceUpMessage(message, card, side, row, *(uint32_t *)place, 1);
            CALL(Hint_Set, 4);
            if (CALL(Effect_CanUseFaceUp, message, 0) != 0) return 8;
            return 0;
        }
        return 0;
    }

    r = CALL(Card_Type, card) & 0xffff;
    if (r == TYPE_TRAP) {
        if ((place[6] & 2) == 0) {                                         /* still face down */
            CALL(Hint_Set, 4);
            if ((place[7] & 4) == 0) {                                     /* may_use */
                CALL(Hint_Set, 1);
                goto done;
            }
            goto try_use_set;
        }
        if (CALL(Card_IsMonster, card) != 0) goto done;
        if (CALL(Card_HasFieldEffect, card & 0xffff) == 0) goto done;
        BuildFaceUpMessage(message, card, side, row, *(uint32_t *)place, 0);
        CALL(Hint_Set, 4);
        if (CALL(Effect_CanUseFaceUp, message, 0) != 0) result = 8;
    } else if (r == TYPE_SPELL) {
        uint32_t quick_play;
        uint16_t phase, phase_bits;
        if ((place[6] & 2) != 0) {                                         /* face up */
            if (CALL(Card_IsMonster, card) != 0) goto done;
            if (CALL(Card_HasFieldEffect, card & 0xffff) == 0) goto done;
            CALL(Hint_Set, 4);
            if (CALL(Place_CanUseFaceUp, side, (uint32_t)(row + 5), card & 0xffff) != 0) result = 8;
            goto done;
        }
        CALL(Hint_Set, 4);
        if ((place[7] & 4) == 0) goto done;                                /* may_use */
        quick_play = ((CALL(Card_SpellIcon, card) & 0xffff) == 5) ? 1 : 0; /* quick-play spell */
        phase = GAME_VAR(uint16_t, ADDR(Duel_Phase));
        phase_bits = phase & 0xe;
        if ((phase_bits == 4 || phase_bits == 8) && (((uint8_t)phase ^ Duel_Seats) & 1) == 0) {
            quick_play = 1;                                                /* own main phase */
        }
        if (phase_bits == 2) {                                             /* standby phase */
            if ((CALL(Card_Kind, card) & 0xffff) != KIND_CURSE_OF_FIEND) {
                phase = GAME_VAR(uint16_t, ADDR(Duel_Phase));
                goto check_quick_play;
            }
            goto activate;
        }
    check_quick_play:
        if (quick_play == 0) {
            if ((phase & 0xe) == 6) {                                      /* battle phase */
                CALL(Hint_Set, 5);
            }
            goto done;
        }
    activate:
        if ((CALL(Card_SpellIcon, card) & 0xffff) == 3) {                  /* equip spell */
            CALL(Hint_Set, 10);
        }
    try_use_set:
        if (CALL(Place_CanUseSet, side, (uint32_t)(row + 5), card & 0xffff) != 0) result = 8;
    } else {
        goto done;
    }

done:
    if (CALL(Card_IsMonster, card) == 0 && CALL(Place_HasMark, side, LINK_LASTING_MARK, KIND_COLD_WAVE) != 0) {
        result &= 0xfff7;                          /* Cold Wave: it may not be activated this turn */
    }
    return result & 0xffff;
}

/* the menu next to the card under the pointer, 1 while it's open */
GAME_FN(0x5a0cd0, CDECLCALL, uint32_t, Menu_RunAtCursor, (void)) {
    if (CALL(Cursor_IsOnCard) != 0 && (Input_Pressed & INPUT_CANCEL_KEY) == 0) {
        if (CALL(Cursor_HasMoved) != 0 || (Menu_State & 1) == 0) {
            Menu_Cursor = Menu_Cursor & 0xff00;
            CALL(Pointer_HideAction);
            CALL(Menu_Refresh);
        }
        CALL(Cursor_Remember);
        if ((Menu_State & 1) != 0) {
            if (CALL(Menu_Step) != 0) {
                uint8_t *state = (uint8_t *)&Menu_State;
                *state = *state | 4;
                return 1;
            }
        } else {
            Menu_Cursor = Menu_Cursor & 0xff00;
            CALL(Pointer_HideAction);
        }
        return 1;
    }
    Menu_State = Menu_State & 0xfffe;
    Menu_Cursor = Menu_Cursor & 0xff00;
    CALL(Pointer_HideAction);
    return 0;
}

/* keeps where the cursor is now, to come back to later */
GAME_FN(0x5b88a0, CDECLCALL, void, Cursor_Remember, (void)) {
    CURSOR.old.player = CURSOR.now.player;
    CURSOR.old.place = CURSOR.now.place;
    CURSOR.old.index = CURSOR.now.index;
}

GAME_FN(0x5b88d0, CDECLCALL, uint32_t, Cursor_HasMoved, (void)) {
    if (CURSOR.old.index == CURSOR.now.index
        && CURSOR.old.player == CURSOR.now.player
        && CURSOR.old.place == CURSOR.now.place) {
        return 0;
    }
    return 1;
}

/* Menu_State and Menu_Cursor are read 32 bits at a time and written 16 */
#define MENU_STATE_NOW GAME_VAR(uint32_t, ADDR(Menu_State))

/* Menu_State bits 3 to 6 are the picked action, state is what the other bits are taken from */
static void SetMenuAction(uint32_t action, uint32_t state) {
    Menu_State = (uint16_t)(((action & 0xf) << 3) | (state & 0xff87));
}

/* counts up Menu_Cursor's low byte, the step of the menu */
static void NextMenuStep(void) {
    uint32_t cursor = GAME_VAR(uint32_t, ADDR(Menu_Cursor));
    uint8_t step = GAME_VAR(uint8_t, ADDR(Menu_Cursor));
    Menu_Cursor ^= (uint16_t)(((cursor + 1) ^ step) & 0xff);
}

static int PileViewPicked(void) {
    return (GAME_VAR(uint8_t, ADDR(Menu_State)) & 0x78) == MENU_VIEW_PILE << 3;
}

/* Menu_ActionOrder has 13 entries and ends where Deck_StarterRecipe begins.
 * The menu of a card: picks its first action, steps through the others on a click and takes the one confirmed */
GAME_FN(0x5b8910, CDECLCALL, uint32_t, Menu_Step, (void)) {
    uint16_t actions = Menu_Actions;
    uint32_t *order = (uint32_t *)ADDR(Menu_ActionOrder);

    if (actions == 0) {
        Menu_State &= 0xfffe;
        Menu_Cursor &= 0xff00;
        CALL(Pointer_HideAction);
        return 0;
    }

    uint32_t step = GAME_VAR(uint32_t, ADDR(Menu_Cursor)) & 0xff;
    if (step == 0) {
        Cursor_WasMoved &= 0xfffe;
        SetMenuAction(order[0], MENU_STATE_NOW);
        int first = 0;
        int found = 0;
        uint32_t *entry = order;
        do {
            if (actions & 1u << (*entry & 31)) {
                found = 1;
                break;
            }
            entry++;
            first++;
        } while ((uint32_t)entry < ADDR(Deck_StarterRecipe));
        if (found)
            SetMenuAction(order[first], MENU_STATE_NOW);
        CALL(Cursor_Remember);
        if (PileViewPicked())
            CALL(Pointer_HideAction);
        else
            CALL(Pointer_ShowAction, (MENU_STATE_NOW >> 3) & 0xf);
        NextMenuStep();
        return 0;
    }
    if (step != 1) {
        Menu_State &= 0xfffe;
        Menu_Cursor &= 0xff00;
        return 0;
    }

    uint16_t card = (uint16_t)CALL(Cursor_GetCard);
    uint32_t pressed = Input_Pressed;
    if (card != 0 && (pressed & INPUT_RIGHT_CLICK)) {
        pressed = (pressed & ~INPUT_RIGHT_CLICK) | INPUT_NEXT_ACTION;
        Input_Pressed = pressed;
    }
    if (pressed & INPUT_NEXT_ACTION) {
        uint32_t state = MENU_STATE_NOW;
        uint32_t current = (state >> 3) & 0xf;
        uint32_t *entry = order;
        int next = 0;
        do {
            if (current == *entry)
                break;
            entry++;
            next++;
        } while ((uint32_t)entry < ADDR(Deck_StarterRecipe));
        next++;
        if (next < 26) {
            do {
                uint32_t open = Menu_Actions;
                int i = next % 13;
                if (open & 1u << (order[i] & 31)) {
                    SetMenuAction(order[next % 13], state);
                    state = MENU_STATE_NOW;
                    break;
                }
                next++;
            } while (next < 26);
        }
        if (PileViewPicked())
            CALL(Pointer_HideAction);
        else
            CALL(Pointer_ShowAction, (state >> 3) & 0xf);
        CALL(Sound_PlayMenu, 0);
    }
    if (!CALL(Pick_IsConfirmed))
        return 0;

    GAME_VAR(uint8_t, ADDR(Menu_State)) |= 2;
    Menu_Cursor &= 0xff;
    card = (uint16_t)CALL(Cursor_GetCard);
    uint32_t cursor_index = Cursor_Index;
    uint32_t cursor_place = Cursor_Place;
    Menu_Card = card;
    Card *first = (Card *)CALL(Card_At, Cursor_Player, cursor_place, cursor_index);
    cursor_index = Cursor_Index;
    cursor_place = Cursor_Place;
    Card *second = (Card *)CALL(Card_At, Cursor_Player, cursor_place, cursor_index);

    /* Card_Serial, the two halves from two lookups of the card */
    uint8_t old_index = GAME_VAR(uint8_t, ADDR(Menu_Index));
    uint32_t serial = second->owner + first->copy * 2;
    Menu_Serial ^= (uint16_t)(uint8_t)((uint8_t)serial ^ GAME_VAR(uint8_t, ADDR(Menu_Serial)));

    uint8_t row = (uint8_t)(GAME_VAR(uint8_t, ADDR(Cursor_Place)) << 1) | (GAME_VAR(uint8_t, ADDR(Cursor_Player)) & 1);
    uint16_t spot = (uint16_t)((row << 8) | GAME_VAR(uint8_t, ADDR(Menu_Place)));
    uint8_t index_change = GAME_VAR(uint8_t, ADDR(Cursor_Index)) ^ old_index;
    uint8_t old_step = GAME_VAR(uint8_t, ADDR(Menu_Cursor));
    Menu_Place = spot;
    uint32_t cursor = GAME_VAR(uint32_t, ADDR(Menu_Cursor));
    Menu_Index ^= (uint16_t)index_change;
    Menu_Cursor ^= (uint16_t)(((cursor + 1) ^ old_step) & 0xff);
    CALL(Sound_PlayMenu, 1);
    CALL(Pointer_HideAction);
    return 1;
}

/* runs the picked menu action, and marks that the turn's player has acted */
GAME_FN(0x5b8c00, CDECLCALL, uint32_t, Menu_Run, (void))
{
    if (!(GAME_VAR(uint8_t, ADDR(Menu_State)) & 4)) return 0;    /* on_table */
    CALL(Menu_DoPicked);
    if (GAME_VAR(uint8_t, ADDR(Menu_State)) & 2) return 1;       /* is_picked */
    Menu_State &= 0xfffb;
    uint8_t state = GAME_VAR(uint8_t, ADDR(Menu_State)), turn = Duel_Phase;
    if (!(state & 2) && (turn & 0xe) == 4 && (state & 0x78) != MENU_VIEW_PILE << 3)
        CALL(Player_ChangeFlag, turn & 1, PLAYER_FLAG_HAS_ACTED, 1);
    return 1;
}

/* does what the player picked in the table's menu */
#define PICKED Menu_Card   /* the card */
#define MENU Menu_State
#define MENU_STEP Menu_Cursor
#define WHERE Menu_Place    /* the player in bit 8, the place above it */
#define INDEX GAME_VAR(uint8_t, ADDR(Menu_Index))
#define PICKED_SERIAL GAME_VAR(uint8_t, ADDR(Menu_Serial))

GAME_FN(0x5b8c60, CDECLCALL, void, Menu_DoPicked, (void))
{
    uint32_t player = WHERE >> 8 & 1, place = WHERE >> 9, at, open, theirs, move;
    switch (MENU >> 3 & 0xf) {
    case 5: case 6:
        if (WHERE & 0xfe00) break;
        CALL(Menu_DoSwitchPosition, MENU >> 3 & 0xf);
        return;
    case 1:
        if (WHERE & 0xfe00) break;
        CALL_CDECL(AT_Menu_DoFlipSummon);
        return;
    case 4:
        if (place != 0xb) break;
        if (TYPE(PICKED) < 0x15) CALL(Menu_StepSummon, 0, 0, 1); else CALL(Menu_DoActivate, 0, 0, 0);
        return;
    case 0: CALL(Menu_StepSummon, 1, 0, 1); return;
    case 10: CALL(Menu_StepSummon, 1, 1, 0); return;
    case 11: CALL(Menu_StepSummon, 0, 1, 0); return;
    case 3:
        switch (place) {
        case 11:
            if (TYPE(PICKED) < 0x15) switch (KIND(PICKED)) {
                case 0x47: CALL(Player_ChangeFlag, WHERE >> 8 & 1, 0x11, 1); break;
                case 0x1a8:
                    Trigger_Count |= 0x80;
                    CALL(Player_PayChainEnergy, WHERE >> 8 & 1);
                    CALL(Hand_Use, WHERE >> 8 & 1, INDEX, player);
                    CALL(Effect_QueueAlways, (WHERE & 0xff00) << 23 | PICKED | 0x4e0000, PICKED_SERIAL, player, INDEX, player);
                default: goto done;
            }
            CALL(Menu_DoActivate, 1, 0, 0);
            return;
        case 5: case 10:
            at = INDEX + place;
            open = 1;
            if (!(PLACE(player, at)[6] & 2)) { open = 0; CALL(Event_Post, (player ? 0x8000 : 0) | 0x91, at, 0, 0); }
            theirs = player != TURN_OF;
            move = (((theirs | player << 7) << 3 | open) << 5 | (at & 0x1f)) << 16 | PICKED;
            CALL(Effect_QueueAlways, move, PICKED_SERIAL);
            break;
        case 0:
            theirs = (WHERE >> 8 ^ Duel_Phase) & 1;
            CALL(Effect_QueueAlways, ((WHERE & 0xff00) | theirs << 1) << 23 | (INDEX & 0x1f) << 16 | PICKED | 0x200000, PICKED_SERIAL);
            break;
        case 13: case 14: CALL(Menu_DoSearchCard, 0, player, place); break;
        }
        break;
    case 2:
        GAME_VAR(uint16_t, ADDR(Battle_State)) = (GAME_VAR(uint16_t, ADDR(Battle_State)) & 0xf8ff) | (INDEX & 7) << 8;
        Duel_PhaseStep = (Duel_PhaseStep & 0xff02) | 2;
        break;
    case 7: Duel_TurnSubStep++; break;
    case 8:
        switch (MENU_STEP >> 8) {
        case 0:
            SHOW(6);
            CALL(Dialog_SetKind, 1, 0, 6);
            MENU_STEP += 0x100;
            return;
        case 1:
            if (ANSWER) CALL(Event_Post, (WHERE & 0xff00) << 7 | 0x40, 1, 0, 0);
            break;
        default: return;
        }
        break;
    case 12:
        CALL(CardViews_FlashPile, player, place);
        player = WHERE >> 8 & 1, place = WHERE >> 9;
        CALL(Selection_Open, player, place - 11, -1, place, player, place);
        CALL(Sound_PlayMenu, 1, player, place - 11, -1, place, player, place);
        break;
    }
done:
    MENU &= ~2;
    MENU_STEP &= 0xff;
}
