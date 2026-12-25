/* The battle phase up to the attack */
#include "../types/battle.h"
#include "../cards.h"
#include "../types/chain.h"
#include "../types/cpu.h"
#include "../types/cursor.h"

GAME_FN(0x5a0d60, CDECLCALL, void, Player_UpdateAttackers, (uint32_t base, uint32_t side, uint32_t unused, int32_t clear)) {
    Player *player = (Player *)(uintptr_t)(base + (side & 1) * sizeof(Player));
    uint16_t saved_attacked = player->has_attacked;
    player->can_attack = 0;
    if (clear != 0) {
        player->has_attacked = 0;
    }
    for (int32_t place = 0; place < 5; place++) {
        if (CALL(Monster_CanAttack, side, place, 1) != 0) {
            player->can_attack |= (uint16_t)(1u << place);
        }
    }
    player->has_attacked = saved_attacked;
}

/* Whether the player has any monster that can attack now. */
GAME_FN(0x5a0dd0, CDECLCALL, uint32_t, Player_CanBattle, (uint32_t player)) {
    if (Duel_Turn == 0) {
        return 0;
    }
    if ((PLAYER_OF(player)->places[PLACE_ITSELF].state & (1u << PLAYER_FLAG_NO_BATTLE)) != 0) {
        return 0;
    }
    CALL(Player_UpdateAttackers, ADDR(Player_LifePoints), player, 0, 1);
    return PLAYER_OF(player)->can_attack != 0;
}

/* Counts the defender's monsters the attacker can reach and remembers both fighters' serial numbers. */
GAME_FN(0x5a0e30, CDECLCALL, void, Battle_RememberTargets, (void)) {
    uint32_t count = 0;
    int32_t position = 0;
    do {
        uint32_t state = Battle_State & 0xffff;
        uint32_t can_fight = CALL(Monster_CanFight, state & 1, (state >> 8) & 7, (state >> 1) & 1, (uint32_t)position);
        if (can_fight != 0) count++;
        position++;
    } while (position <= 4);

    uint32_t monsters = CALL(Field_CountMonsters, (Battle_State >> 1) & 1);
    Battle_TargetCount = (uint16_t)(((count & 0xff) << 8) | (monsters & 0xff));

    position = 0;
    do {
        uint32_t state = Battle_State & 0xffff;
        uint32_t player, place;
        if (position == 0) {
            player = state & 1;
            place = state >> 8;
        } else {
            player = (state >> 1) & 1;
            place = state >> 0xb;
        }
        player &= 1;
        place &= 7;
        uint32_t card = GAME_VAR(uint32_t, ADDR(Place_Card) + (place * 0x24 + player * 0x351) * 4);
        uint32_t serial = ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
        position++;
        GAME_VAR(uint16_t, ADDR(Battle_TargetCount) + position * 2) = (uint16_t)serial;
    } while (position < 2);
}

static inline uint32_t Serial_Of(uint32_t card)
{
    return ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
}

/* the attack is over, the battle goes back to its step 1 */
static void Battle_CallOff(void)
{
    uint8_t phase = Duel_Phase;
    GAME_VAR(uint16_t, ADDR(Battle_State)) &= 0xfffb;
    Duel_PhaseStep &= 0xff00;
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = phase | 0x100;
}

/* did something change so that the attacker has to choose again? */
static uint32_t Battle_NeedsNewTarget(uint32_t changed)
{
    if (BATTLE.is_direct) {
        if ((int32_t)CALL(Field_CountMonsters, BATTLE.defender) > 0 &&
            CALL(Monster_CanHitPlayer, BATTLE.attacker, BATTLE.attacker_place) == 0 &&
            CALL(Monster_AttacksDirectly, BATTLE.attacker, BATTLE.attacker_place) == 0)
            return 1;
        return changed;
    }

    uint32_t defender = BATTLE.defender;
    uint32_t target = BATTLE.target_place;
    uint32_t card = PLACE_OF(defender, target)->card.word;
    if ((card & 0xfff) == 0 || BATTLE.target_serial != Serial_Of(card))
        return 1;
    if (CALL(Place_CountAffecting, defender, target, 0x422) != 0)
        return changed;

    for (uint32_t zone = 0; zone < 5; zone++) {
        uint32_t now = Battle_State & 0xffff;
        if (zone == ((now >> 0xb) & 7))
            continue;
        uint32_t player = (now >> 1) & 1;
        if (PLACE_OF(player, zone)->card.id != 0 && CALL(Place_CountAffecting, player, zone, 0x422) != 0)
            return 1;
    }
    return changed;
}

/* 1 if the attack was called off or has to pick another target */
GAME_FN(0x5a0f00, CDECLCALL, uint32_t, Battle_CheckTargets, (void))
{
    uint32_t player = BATTLE.attacker;
    uint32_t place = BATTLE.attacker_place;

    if (BATTLE.attacker_serial != Serial_Of(PLACE_OF(player, place)->card.word)) {
        Battle_CallOff();
        return 1;
    }
    if (CALL(Monster_CanAttack, player, place, 0) == 0) {
        CALL(Event_Post, Battle_State << 15 | EVENT_MARK_ATTACKED, BATTLE.attacker_place, 1, 0);
        Battle_CallOff();
        return 1;
    }

    uint32_t count = 0;
    for (uint32_t i = 0; i < 5; i++) {
        if (CALL(Monster_CanFight, BATTLE.attacker, BATTLE.attacker_place, BATTLE.defender, i) != 0)
            count++;
    }
    uint32_t changed = 0;
    if (CALL(Field_CountMonsters, BATTLE.defender) != BATTLE.monster_count)
        changed = 1;
    if (count != BATTLE.target_count)
        changed = 1;
    if (Battle_NeedsNewTarget(changed) == 0)
        return 0;

    uint8_t phase = Duel_Phase;
    uint32_t state = Battle_State;
    Duel_PhaseStep &= 0xff00;
    BATTLE.state = (state & 0xfffb) | 0x80;    /* not direct any more, a new target */
    uint32_t attacker_place = (Battle_State >> 8) & 7;
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = phase | 0x200;
    CALL(AttackDisplay_SetAttacker, attacker_place);
    CALL(Place_ChangeFlag, BATTLE.attacker, BATTLE.attacker_place, 0x11, 1);
    return 1;
}

GAME_FN(0x5a1200, CDECLCALL, uint32_t, BattleStep_Start, (int32_t player)) {
    CALL(Event_Post, EVENT_OF(player, EVENT_START_BATTLE), 1, 0, 0);
    CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_BATTLE_PHASE), 0, 0, 0);
    return 1;
}

/* the player goes on from the battle phase, with or without a main phase 2 after it */
static void end_battle_step(void) {
    uint32_t phase = Duel_Phase;
    Duel_PhaseStep &= 0xff00;
    DUEL.phase.word = (uint16_t)((phase & 0xff) | (BATTLE_STEP_END << 8));
}

/* on to substep 10, which waits for the player's answer */
static void wait_for_answer(void) {
    uint32_t step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep)) & 0xff0a;
    Duel_PhaseStep = (uint16_t)(step | 0xa);
}

/* one step of a battle: the computer or the player picks the monster that attacks,
 * or the player asks to leave the battle phase */
GAME_FN(0x5a1240, CDECLCALL, uint32_t, BattleStep_PickAttacker, (uint32_t player)) {
    uint32_t substep = DUEL.battle_substep;
    BATTLE.attacker = player;

    switch (substep) {
    case 0: {
        CALL(Duel_ChangeFlag, DUEL_FLAG_IN_DAMAGE, 0);
        CALL(Player_UpdateAttackers, ADDR(PLAYERS[0]), player, 0, 0);
        uint32_t viewer = SEATS.viewer;
        BATTLE.is_direct = 0;
        BATTLE.zero_attack = 0;
        BATTLE.by_effect = 0;
        if (player == viewer)
            CALL(Cursor_Set, player, 0, 0);
        CALL(Event_Post, EVENT_SHOW_ATTACKERS, PLAYER_OF(player)->can_attack, 0, 0);
        uint32_t step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
        uint32_t low = GAME_VAR(uint8_t, ADDR(Duel_PhaseStep));
        Duel_PhaseStep ^= (uint16_t)(((step + 1) ^ low) & 0xff);
        return 0;
    }
    case 1: {
        if (IS_COMPUTER(player)) {
            if (CALL(Cpu_PickAttacker, player) != 0) {
                uint32_t pick = CPU_PLAN.attack.attacker;
                BATTLE.state = (BATTLE.state & 0xf8e7) | (pick << 8);
                return 1;
            }
            end_battle_step();
            return 0;
        }
        uint32_t picked = 0;
        if (CALL(Menu_RunAtCursor) != 0)
            return 0;
        uint32_t clicked = CALL(Phase_GetClicked);
        if ((int32_t)clicked > 0 && CALL(Player_HasMark, player, KIND_WEATHER_REPORT) != 0) {
            picked = 2;
        } else if (clicked == PHASE_MAIN2) {
            CALL(Sound_PlayMenu, 1);
            Dialog_Answer = 0;
            wait_for_answer();
            return 0;
        } else if (clicked == PHASE_END) {
            CALL(Sound_PlayMenu, 1);
            Dialog_Answer = 1;
            wait_for_answer();
            return 0;
        }
        if (Input_Pressed & INPUT_CANCEL)
            picked = CALL(Player_HasMark, player, KIND_WEATHER_REPORT) + 1;
        if (picked == 0)
            return 0;
        CALL(Dialog_SetText, 0xdd - (picked == 2));
        CALL(Dialog_SetKind, DIALOG_THREE_CHOICES, 2);
        wait_for_answer();
        return 0;
    }
    case 10: {
        if (Dialog_Answer == 2) {
            uint16_t step = Duel_PhaseStep;
            Duel_PhaseStep = (uint16_t)((step & 0xff01) | 1);
            return 0;
        }
        uint32_t has_mark = CALL(Player_HasMark, player, KIND_WEATHER_REPORT);
        uint32_t diff = Dialog_Answer - has_mark;
        if (diff == 0xffffffff) {
            uint32_t phase = Duel_Phase;
            Duel_PhaseStep &= 0xff00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x7fff;
            DUEL.phase.word = (uint16_t)((phase & 0xff) | (BATTLE_STEP_END << 8));
            return 0;
        }
        if (diff == 0) {
            uint32_t phase = Duel_Phase;
            Duel_PhaseStep &= 0xff00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x7fff;
            DUEL.phase.word = (uint16_t)((phase & 0xff) | (BATTLE_STEP_END << 8));
            CALL(Player_DropMark, player, KIND_WEATHER_REPORT, 1);
            return 0;
        }
        if (diff == 1) {
            uint32_t phase = Duel_Phase;
            Duel_PhaseStep &= 0xff00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) |= 0x8000;
            DUEL.phase.word = (uint16_t)((phase & 0xff) | (BATTLE_STEP_END << 8));
            return 0;
        }
        return 0;
    }
    }
    BATTLE.is_paid = 0;
    BATTLE.costs_done = 0;
    BATTLE.new_target = 0;
    CALL(AttackDisplay_SetAttacker, BATTLE.attacker_place);
    return 1;
}

#define DS_S32 Battle_State
#define DS_S16 GAME_VAR(uint16_t, ADDR(Battle_State))
#define DS_SB1 Battle_Places
#define DS_R32 GAME_VAR(uint32_t, ADDR(Duel_PhaseStep))
#define DS_R16 Duel_PhaseStep

static uint32_t sub_5a1580_flag(uint32_t v) { return v ? 0x8000u : 0u; }

static void sub_5a1580_setR(uint32_t mask, uint32_t v) { DS_R16 = (uint16_t)((DS_R32 & mask) | v); }

static void sub_5a1580_setFB(void) {
    uint32_t a = Duel_Phase;
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = (uint16_t)(a | 0x100);
}

static void sub_5a1580_inc(void) {
    uint32_t r = DS_R32;
    DS_R16 ^= (uint16_t)(uint8_t)(((uint8_t)(r + 1)) ^ (uint8_t)r);
}

GAME_FN(0x5a1580, CDECLCALL, uint32_t, BattleStep_PickTarget, (uint32_t p)) {
    uint32_t t = ((p + 1) << 15) - (p + 1);
    t <<= 1;
    t ^= (uint8_t)DS_S32;
    t &= 2;
    DS_S16 ^= (uint16_t)t;

    switch (DS_R32 & 0xff) {
    case 0: {
        uint32_t edi;
        if (CALL(Monster_CanHitPlayer, p, (DS_S32 >> 8) & 7) != 0) goto set4;
        if (CALL(Monster_IgnoresSpells, p, (DS_S32 >> 8) & 7) == 0) {
            edi = 1 - p;
            if ((int32_t)CALL(Field_CountAffected, edi, 0x422) > 0) {
                uint32_t b;
                CALL(Event_Post, sub_5a1580_flag(edi) | 0x1e, 0x422, 0, 0);
                if (CALL(Field_CountAffected, edi, 0x422) != 1) goto set2;
                b = 0;
                do {
                    if (CALL(Place_CountAffecting, edi, b, 0x422) != 0) break;
                    b++;
                } while ((int32_t)b < 5);
                {
                    uint32_t v = ((b & 7) << 11) | (DS_S32 & 0xc7ff);
                    uint32_t r = DS_R32;
                    DS_S16 = (uint16_t)v;
                    DS_R16 = (uint16_t)((r & 0xff04) | 4);
                }
                return 0;
            }
        }
        if (CALL(Monster_AttacksDirectly, p, (DS_S32 >> 8) & 7) == 0) goto set2;
        {
            uint32_t v = Duel_Seats;
            v = (v >> 1) & 3;
            if (((v >> (p & 31)) & 1) != 0) goto set4;
        }
        CALL(Dialog_SetText, 0xdf);
        CALL(Dialog_SetKind, 1, 0);
        sub_5a1580_setR(0xff01, 1);
        return 0;
    set2:
        sub_5a1580_setR(0xff02, 2);
        return 0;
    set4:
        DS_S16 |= 4;
        sub_5a1580_setR(0xff04, 4);
        return 0;
    }
    case 1:
        if (Dialog_Answer != 0) {
            DS_S16 |= 4;
            sub_5a1580_setR(0xff04, 4);
            return 0;
        }
        sub_5a1580_inc();
        return 0;
    case 2: {
        uint32_t v = Duel_Seats;
        v = (v >> 1) & 3;
        if (((v >> (p & 31)) & 1) == 0) {
            CALL(AttackDisplay_AwaitTarget);
            sub_5a1580_inc();
            return 0;
        }
        if (CALL(Cpu_PickBattleTarget, p, (DS_S32 >> 8) & 7) == 0) {
            CALL(Event_Post, sub_5a1580_flag(p) | 0x35, DS_SB1 & 7, 1, 0);
            DS_R16 &= 0xff00;
            sub_5a1580_setFB();
            return 0;
        }
        {
            uint32_t a = Cpu_Attack;
            uint32_t n, a2, a3, a4;
            if (a & 2) {
                DS_S16 |= 4;
                sub_5a1580_setR(0xff04, 4);
                return 0;
            }
            n = ((a & 0x380) << 4) | (DS_S32 & 0xc7ff);
            DS_S16 = (uint16_t)n;
            a4 = (((uint8_t)n >> 1) & 1) + 1;
            a3 = (DS_S32 >> 11) & 7;
            a2 = DS_SB1 & 7;
            CALL(Event_Post, sub_5a1580_flag(p) | 0x33, a2, a3, a4);
        }
        return 1;
    }
    case 3:
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xf00000) == 0 ||
            CALL(Monster_CanFight, p, (DS_S32 >> 8) & 7, Cursor_Player, Cursor_Index) == 0 ||
            CALL(Pick_IsConfirmed) == 0) {
            if ((Input_Pressed & 0x102) != 0) {
                CALL(Sound_PlayMenu, 2);
                CALL(Cursor_Set, p, 0, (DS_S32 >> 8) & 7);
                DS_R16 &= 0xff00;
                sub_5a1580_setFB();
                if (((uint8_t)DS_S32 & 0x80) != 0) {
                    uint32_t s = DS_S32;
                    CALL(Event_Post, (s << 15) | 0x35, DS_SB1 & 7, 1, 0);
                }
            }
            return 0;
        }
        {
            uint32_t e = GAME_VAR(uint8_t, ADDR(Cursor_Index)) & 7;
            DS_S16 = (uint16_t)((e << 11) | (DS_S32 & 0xc7ff));
        }
        sub_5a1580_inc();
        return 0;
    case 4:
        if (((uint8_t)DS_S32 & 4) != 0) {
            uint32_t c;
            CALL(Event_Post, sub_5a1580_flag(p) | 0x34, DS_SB1 & 7, 1, 0);
            c = DS_S32 & 0xefff;
            c |= 0x2800;
            DS_S16 = (uint16_t)c;
            return 1;
        } else {
            uint32_t s = DS_S32;
            uint32_t a4 = (((uint8_t)s >> 1) & 1) + 1;
            uint32_t a3 = (s >> 11) & 7;
            uint32_t a2 = DS_SB1 & 7;
            CALL(Event_Post, sub_5a1580_flag(p) | 0x33, a2, a3, a4);
        }
        return 1;
    default:
        return 1;
    }
}

/* what some monsters ask for an attack: life points, another monster or a coin toss */
GAME_FN(0x5a1a00, CDECLCALL, uint32_t, BattleStep_AttackerPays, (uint32_t player))
{
    uint32_t id = ID(PLACE(player, Battle_State >> 8 & 7));
    switch (DUEL.battle_substep) {
    case 0:
        if (GAME_VAR(uint8_t, ADDR(Battle_State)) & 8) return 1;
        if (!CALL(Monster_CanAttack, player, Battle_State >> 8 & 7, 1)) {
            send_message(EVENT_OF(player, EVENT_MARK_ATTACKED), Battle_Places & 7, 1, 0);
            DUEL.phase.battle_step = BATTLE_STEP_PICK_ATTACKER;
            return 0;
        }
        CALL(Battle_RememberTargets);
        GAME_VAR(uint8_t, ADDR(Battle_State)) |= 8;
        switch (KIND(id)) {
        case 0x16e:
            if (COMPUTER(player)) ANSWER = 0;
            else {
                SHOW(0x38);
                YES_OR_NO(7, 0);
            }
            DUEL.battle_substep = 200;
            return 0;
        case 0x226:
            CALL(Player_PayLife, player, 1000);
            return 1;
        case 0x2d6:
        case 0x2d7:
        case 0x2d8:
        case 0x2fe:
            CALL(Player_PayLife, player, 500);
            return 1;
        case 0x2e8:
        case 0x2f9:
            if (COMPUTER(player)) {
                int32_t given = CALL(Cpu_PickTribute, player, (Battle_Places & 7) << 8 | (player & 0xff), 0);
                if (given >= 0) {
                    CALL(Place_Tribute, given & 0xff, given >> 8 & 0xff);
                    return 1;
                }
                send_message(Battle_State << 15 | 0x35, Battle_Places & 7, 1, 0);
                DUEL.battle_substep = 0;
                DUEL.phase.battle_step = BATTLE_STEP_PICK_ATTACKER;
                return 0;
            }
            SHOW(0xe0);
            DUEL.battle_substep = 100;
            return 0;
        }
        return 1;
    case 100:
        if (CALL(Pick_ClickedOn, 0xf000f0)) {
            uint32_t i = Cursor_Index + Cursor_Place;
            uint32_t whose = Cursor_Player;
            if (!CALL(Place_CanTribute, player, whose, i)
                || (whose == player && i == (Battle_State >> 8 & 7))
                || !CALL(Pick_IsConfirmed)) return 0;
            CALL(Place_Tribute, whose, i);
            DUEL.battle_substep++;
        }
        return 0;
    case 101:
        return !CALL(Battle_CheckTargets, player);
    case 200: {
        uint32_t thrown = CALL(Rand_Range, 2);
        send_message(EVENT_OF(player, EVENT_TOSS_COIN), ANSWER, thrown, Battle_Places & 7);
        if (thrown != ANSWER) {
            uint32_t half = CALL(Half_RoundDown, COUNT(player, 0));
            CALL(Player_PayLife, player, half);
        }
        break;
    }
    }
    return 1;
}

/* Gravekeeper's Servant and Archfiend Interceptor, once per attack */
GAME_FN(0x5a1e50, CDECLCALL, uint32_t, BattleStep_AttackCosts, (uint32_t player))
{
    uint32_t side = Battle_State >> 1 & 1;
    if (GAME_VAR(uint8_t, ADDR(Battle_State)) & 0x10) return 1;
    GAME_VAR(uint16_t, ADDR(Battle_State)) |= 0x10;
    if (CALL(Monster_IgnoresSpells, player, Battle_State >> 8 & 7)) return 1;
    int32_t count = CALL(Field_CountActive, side, KIND_GRAVEKEEPERS_SERVANT);
    if (count > 0) {
        send_message(EVENT_OF(side, EVENT_SHOW_WORKING), KIND_GRAVEKEEPERS_SERVANT, 0, 0);
        CALL(Deck_DiscardTop, player, count, 1);
    }
    count = CALL(Field_CountActiveBoth, KIND_ARCHFIEND_INTERCEPTOR);
    if (count > 0) {
        send_message(EVENT_OF(player, EVENT_SHOW_WORKING), KIND_ARCHFIEND_INTERCEPTOR, 1, 0);
        CALL(Player_PayLife, player, count * 500);
    }
    return 1;
}

/* moves the battle substep, the low byte of Duel_PhaseStep, one forward */
static uint32_t NextBattleSubstep(void) {
    uint32_t step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
    uint8_t low = (uint8_t)step;
    uint32_t next = ((step + 1) ^ low) & 0xff;
    uint16_t word = Duel_PhaseStep;
    Duel_PhaseStep = (uint16_t)(word ^ (uint16_t)next);
    return 0;
}

/* face up, and neither negated nor in use */
static int spell_works(const Place *spot) {
    uint32_t state = *(const volatile uint32_t *)&spot->state;
    uint32_t flags = *(const volatile uint8_t *)&spot->flags;
    return ((flags >> 1) & ~(state >> PLACE_FLAG_NEGATED) & ~(state >> PLACE_FLAG_IN_USE) & 1) != 0;
}

/* the declared attack's two places, the way effects and triggers get them */
static uint32_t attack_targets(uint32_t attacker, uint32_t defender) {
    uint32_t battle = Battle_State;
    return (((battle >> 11) & 7) << 24) | ((defender & 1) << 16) | (((battle >> 8) & 7) << 8) | (attacker & 0xff);
}

/* the attack is declared, one state at a time: the targets are remembered, cards that answer to a
 * declaration get their say, and the declare trigger is posted */
GAME_FN(0x5a1f30, CDECLCALL, uint32_t, BattleStep_Declare, (uint32_t attacker)) {
    uint32_t step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
    uint32_t defender = BATTLE.defender;
    uint32_t substep = step & 0xff;

    switch (substep) {
    case 0:
        CALL(Battle_RememberTargets);
        return NextBattleSubstep();

    case 1:
        /* The Dark Door marks the attacking monster */
        if (CALL(Field_CountActiveBoth, KIND_THE_DARK_DOOR) != 0) {
            uint32_t place = BATTLE.attacker_place;
            uint32_t side = attacker & 1;
            uint32_t card = *(const volatile uint32_t *)&PLAYERS[side].places[place].card.word;
            uint32_t serial = Card_Serial(card) & 0xff;
            uint32_t mark = (serial << 8) | LINK_MARK;
            uint32_t id = CALL(Card_FromKind, KIND_THE_DARK_DOOR, mark);
            CALL(Player_AddMark, attacker, id, mark);
        }
        return NextBattleSubstep();

    case 2: {
        /* Mirror Wall on the defender's side ties itself to the attacking monster while it works */
        uint32_t other = 1 - attacker;
        uint32_t place;
        for (place = 5; place < 10; place++) {
            Place *spot = &PLAYERS[other & 1].places[place];
            uint32_t kind = CALL(Card_Kind, *(const volatile uint16_t *)&spot->card & 0xfff);
            if ((uint16_t)kind == KIND_MIRROR_WALL && spell_works(spot)) {
                uint32_t battle = Battle_State;
                int32_t found = (int32_t)CALL(Place_FindLink, attacker, (battle >> 8) & 7, other, place);
                if (found < 0) {
                    uint32_t shown = *(const volatile uint16_t *)&spot->card & 0xfff;
                    CALL(Event_ShowEffect, other, shown, place);
                    uint32_t attacker_place = BATTLE.attacker_place;
                    CALL(Event_AddLink, other, TABLE_SPOT(other & 0xff, place),
                         TABLE_SPOT(attacker & 0xff, attacker_place), LINK_WHILE_OUT);
                }
            }
        }
        return NextBattleSubstep();
    }

    case 3: {
        if (CALL(Battle_CheckTargets, attacker) != 0)
            return 0;
        CALL(Duel_ChangeFlag, DUEL_FLAG_ATTACK_DECLARED, 1);
        /* Fairy Box on the defender's side queues its effect against this attack */
        if (CALL(Field_CountActive, defender, KIND_FAIRY_BOX) != 0) {
            uint32_t place;
            for (place = 5; place < 10; place++) {
                Place *spot = &PLAYERS[defender & 1].places[place];
                uint32_t kind = CALL(Card_Kind, *(const volatile uint16_t *)&spot->card & 0xfff);
                if ((uint16_t)kind == KIND_FAIRY_BOX && spell_works(spot)) {
                    uint32_t targets = attack_targets(attacker, defender);
                    uint32_t card = *(const volatile uint32_t *)&spot->card.word;
                    uint32_t desc = (((place & 0x1f) | (defender << 15) | 0x2420) << 16) | (card & 0xfff);
                    CALL(Effect_Queue, desc, Card_Serial(card), targets);
                }
            }
        }
        {
            uint32_t targets = attack_targets(attacker, defender);
            CALL(Trigger_Post, DUEL.phase.player, TRIGGER_ATTACK, targets);
        }
        return NextBattleSubstep();
    }

    default: {
        uint32_t result = CALL(Battle_CheckTargets, attacker);
        return (result == 0) ? 1 : 0;
    }
    }
}
