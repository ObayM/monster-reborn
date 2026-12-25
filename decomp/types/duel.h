/* The duel: cards, the places they lie in, and the two players */
#pragma once
#include "../decomp.h"
#include "kinds.h"

/* one of the cards being played with */
typedef union Card {
    uint32_t word;
    struct {
        uint32_t id : 12;           /* which picture and language of which card, Card_Kind() tells which card */
        uint32_t owner : 1;         /* the player whose deck it came from, also the lowest bit of its serial number */
        uint32_t : 1;
        uint32_t was_summoned : 1;  /* properly, so it may be brought back from the graveyard */
        uint32_t : 9;
        uint32_t copy : 7;          /* the rest of the serial number */
        uint32_t : 1;
    };
} Card;
_Static_assert(sizeof(Card) == 4, "Card");

/* the number that tells every card of the duel apart */
static inline uint32_t Card_Serial(uint32_t word) { return (word >> 24 & 0x7f) << 1 | (word >> 12 & 1); }

/* where a card can be. The first eleven are places on the table */
enum place {
    PLACE_MONSTER = 0,      /* to 4 */
    PLACE_SPELL = 5,        /* to 9 */
    PLACE_FIELD = 10,
    PLACE_HAND = 11,
    PLACE_FUSION = 12,
    PLACE_DECK = 13,
    PLACE_GRAVE = 14,
    PLACE_BANISHED = 15,
};
enum card_type { TYPE_TRAP = 0x15, TYPE_SPELL = 0x16 };     /* Card_Type(), below that it's a monster's race */

/* what ties a card to the one behind the link. Marks (3, 0xb to 0xd) name the card and stay after it's gone,
 * the others name its place and go with it */
enum link_kind {
    LINK_EQUIP = 1,
    LINK_TARGET = 2,            /* a lasting card and the monster it was used on */
    LINK_MARK = 3,              /* counted down at the end of a turn */
    LINK_EQUIP_MARK = 4,        /* a monster put back on the table as an equip card */
    LINK_ABSORBED = 5,          /* the monster Relinquished holds */
    LINK_WHILE_OUT = 6,         /* works on the monster as long as the card is face up */
    LINK_FIELD = 8,             /* from a card that works on the whole table */
    LINK_PROHIBITED = 9,        /* the card named for Prohibition */
    LINK_LASTING_MARK = 0xb,    /* like 3, but not counted down */
    LINK_STATS_MARK = 0xc,      /* changed attack or defense, counted down */
    LINK_CONTROL_MARK = 0xd,    /* value: the player who controls the monster now */
};

/* what a card's effect does to another card */
typedef struct Link {
    union {
        uint8_t kind;               /* low 4 bits: enum link_kind */
        struct {
            uint8_t type : 4;       /* enum link_kind */
            uint8_t turns_left : 4; /* marks: how many more turns */
        };
    };
    uint8_t value;                  /* depends on the kind: a player, a serial number, .. */
} Link;
_Static_assert(sizeof(Link) == 2, "Link");

/* a place on the table */
typedef struct Place {
    Card card;                      /* 0x00  id 0: nothing here */
    uint16_t stamp;                 /* 0x04  counts up with every card put down */
    union {
        uint16_t flags;             /* 0x06 */
        struct {
            uint16_t defense : 1;
            uint16_t face_up : 1;
            uint16_t turns : 4;     /* turns counted by the card's effect */
            uint16_t turns_left : 3;    /* counted down */
            uint16_t ready : 1;     /* its effect can be used */
            uint16_t may_use : 1;   /* a set card that can be turned up now */
            uint16_t : 5;
        };
    };
    uint16_t value;                 /* 0x08 */
    uint16_t link_count;            /* 0x0a  effects of other cards on this one */
    uint16_t link_from[32];         /* 0x0c  where the card behind each lies: player, place from bit 8 */
    Link links[32];                 /* 0x4c */
    union {
        uint32_t state;             /* 0x8c  bits: enum place_flag */
        struct {
            uint32_t stolen : 1;    /* the player who has it isn't its owner */
            uint32_t in_use : 1;    /* its effect is on the chain */
            uint32_t used_up : 1;   /* goes to the graveyard after the chain */
            uint32_t special_summoned : 1;
            uint32_t requisitioned : 1; /* counted for Forced Requisition */
            uint32_t negated : 1;
            uint32_t : 10;
            uint32_t normal_summoned : 1;   /* these three only until the turn ends */
            uint32_t position_locked : 1;
            uint32_t attack_locked : 1;
            uint32_t : 13;
        };
    };
} Place;
_Static_assert(sizeof(Place) == 0x90 && offsetof(Place, links) == 0x4c && offsetof(Place, state) == 0x8c, "Place");

/* bits of Place.state, for Place_SetFlag and Place_ChangeFlag. 16 and up are cleared when the turn ends */
enum place_flag {
    PLACE_FLAG_STOLEN = 0,
    PLACE_FLAG_IN_USE = 1,
    PLACE_FLAG_USED_UP = 2,
    PLACE_FLAG_SPECIAL_SUMMONED = 3,
    PLACE_FLAG_REQUISITIONED = 4,
    PLACE_FLAG_NEGATED = 5,
    PLACE_FLAG_NORMAL_SUMMONED = 16,
    PLACE_FLAG_POSITION_LOCKED = 17,
    PLACE_FLAG_ATTACK_LOCKED = 18,
};
/* bits of a player's state (PLAYERS[].places[PLACE_ITSELF].state), for Player_SetFlag and Player_ChangeFlag */
enum player_flag {
    PLAYER_FLAG_SKIP_DRAW = 1,
    PLAYER_FLAG_SKIP_STANDBY = 2,
    PLAYER_FLAG_HAND_OPEN = 3,          /* the other player sees the hand */
    PLAYER_FLAG_SHUFFLE_HAND = 4,       /* it's shuffled afterwards */
    PLAYER_FLAG_SUMMONED = 16,          /* from here only until the turn ends */
    PLAYER_FLAG_NORMAL_SUMMONED = 17,   /* the one normal summon of the turn is used */
    PLAYER_FLAG_NO_BATTLE = 18,
    PLAYER_FLAG_HAS_ACTED = 19,         /* did something in the main phase */
    PLAYER_FLAG_NO_NORMAL_SUMMON = 20,
    PLAYER_FLAG_NO_SPECIAL_SUMMON = 21,
    PLAYER_FLAG_NO_BATTLE_DAMAGE = 22,  /* Waboku */
    PLAYER_FLAG_SKIP_TURN = 23,
    PLAYER_FLAG_LOST_MONSTER = 24,      /* one went to the graveyard, for Last Will */
};
/* bits of Duel.flags, for Duel_SetFlag and Duel_ChangeFlag */
enum duel_flag {
    DUEL_FLAG_IN_DAMAGE = 0,            /* a fight is being worked out */
    DUEL_FLAG_ATTACK_DECLARED = 1,
    DUEL_FLAG_NO_SPELLS = 2,            /* Imperial Order */
    DUEL_FLAG_NO_TRAPS = 3,             /* Jinzo */
    DUEL_FLAG_NO_EQUIPS = 4,
    DUEL_FLAG_NO_FLIP_EFFECTS = 5,
    DUEL_FLAG_NO_EQUIPS_TODAY = 16,     /* from here only until the turn ends */
    DUEL_FLAG_NO_FIELD_SPELLS_TODAY = 17,
    DUEL_FLAG_NO_LASTING_SPELLS_TODAY = 18,
    DUEL_FLAG_NO_LASTING_TRAPS_TODAY = 19,
    DUEL_FLAG_REVERSED = 20,            /* Reverse Trap: what adds attack takes it away */
};

typedef struct Player {
    uint16_t life;                  /* 0x00 */
    uint16_t unknown2;
    uint8_t hand_count;             /* 0x04 */
    uint8_t deck_count;
    uint8_t grave_count;
    uint8_t fusion_count;
    uint8_t banished_count;         /* 0x08 */
    union {
        uint8_t unknown9;
        struct {
            uint8_t decked_out : 1;         /* had to draw from an empty deck */
            uint8_t has_exodia : 1;
            uint8_t has_destiny_board : 1;
            uint8_t : 5;
        };
    };
    uint16_t can_attack;            /* 0x0a  bit n: the monster in place n */
    uint16_t has_attacked;          /* 0x0c */
    uint16_t unknown_e;
    Place places[12];               /* 0x10  the last one is the player, only its links ("marks", effects that stay after
                                     * their card is gone) and its state (Player_SetFlag) are used */
    Card hand[80];                  /* 0x6d0 */
    Card deck[80];                  /* 0x810 */
    Card fusion[15];                /* 0x950 */
    Card grave[95];                 /* 0x98c */
    Card banished[95];              /* 0xb08 */
    uint16_t banished_how[96];      /* 0xc84 */
} Player;
_Static_assert(sizeof(Player) == 0xd44 && offsetof(Player, hand) == 0x6d0 && offsetof(Player, grave) == 0x98c && offsetof(Player, banished_how) == 0xc84, "Player");

#define PLAYERS ((Player *)0xa55d64)
/* a player by number, only the lowest bit counts */
#define PLAYER_OF(player) (&PLAYERS[(player) & 1])
#define PLACE_ITSELF 11     /* the place that stands for the player */
#define PLACE_OF(player, place) (&PLAYERS[(player) & 1].places[place])

/* a card's effect on the chain, or waiting to go there */
typedef struct Effect {
    uint16_t id;                    /* 0x00  the card */
    union {
        uint16_t from;              /* 0x02 */
        struct {
            uint16_t player : 1;    /* who the place belongs to */
            uint16_t place : 5;     /* enum place */
            uint16_t index : 6;     /* in the hand or a pile. On the chain: enum trigger, what it answers */
            uint16_t part : 2;      /* 0 the card is used, 1 its lasting effect, 2 an effect that comes by itself */
            uint16_t by_other : 1;  /* the other player uses it */
            uint16_t cost_paid : 1;
        };
    };
    union {
        uint16_t flags;             /* 0x04 */
        struct {
            uint16_t targets_picked : 1;    /* or it needs none */
            uint16_t destroyed : 1; /* negated and its card destroyed */
            uint16_t negated : 1;   /* it no longer does anything */
            uint16_t to_grave : 1;  /* its card goes to the graveyard though it would stay */
            uint16_t : 1;
            uint16_t serial : 8;
            uint16_t target_count : 3;
        };
    };
    uint16_t targets[5];            /* 0x06  places on the table: player, place from bit 4, the card's serial number from bit 8 */
    uint32_t value;                 /* 0x10 */
} Effect;
_Static_assert(sizeof(Effect) == 0x14 && offsetof(Effect, targets) == 6 && offsetof(Effect, value) == 0x10, "Effect");

#define CHAIN ((Effect *)ADDR(Chain_Links))
#define WAITING ((Effect *)ADDR(Waiting_Effects))
/* the parts of Effect.targets[n] */
#define TARGET_PLAYER(target) ((target) & 0xf)
#define TARGET_PLACE(target) ((target) >> 4 & 0xf)
#define TARGET_SERIAL(target) ((target) >> 8 & 0xff)
/* a place on the table in one number: links, events and the functions that search the table use it, 0xffff is none */
#define TABLE_SPOT(player, place) ((place) << 8 | (player))

/* ---- the duel itself ---- */

enum phase {
    PHASE_DRAW = 0,
    PHASE_STANDBY = 1,
    PHASE_MAIN1 = 2,
    PHASE_BATTLE = 3,
    PHASE_MAIN2 = 4,
    PHASE_END = 5,
    PHASE_BETWEEN = 7,          /* one turn is over, the next hasn't begun */
};
/* what the battle phase is doing: DuelPhase.battle_step, the functions BattleStep_.. */
enum battle_step {
    BATTLE_STEP_START, BATTLE_STEP_PICK_ATTACKER, BATTLE_STEP_PICK_TARGET, BATTLE_STEP_ATTACKER_PAYS,
    BATTLE_STEP_ATTACK_COSTS, BATTLE_STEP_DECLARE, BATTLE_STEP_FLIP_TARGET, BATTLE_STEP_CALCULATE, BATTLE_STEP_DAMAGE,
    BATTLE_STEP_FLIP_EFFECTS, BATTLE_STEP_DESTROY, BATTLE_STEP_NEXT, BATTLE_STEP_END, BATTLE_STEP_CLOSE,
};
enum duel_result { RESULT_NONE, RESULT_WON, RESULT_LOST, RESULT_DRAW };     /* for the player on this screen, SEATS.viewer */
enum duel_mode { MODE_DUEL = 0, MODE_MATCH = 1, MODE_NETWORK = 3, MODE_REPLAY = 4, /* to 6 */ MODE_DEMO = 7 };     /* Duel_Mode */

typedef union DuelPhase {
    uint16_t word;
    struct {
        uint16_t player : 1;        /* whose turn it is */
        uint16_t phase : 3;         /* enum phase */
        uint16_t over_net : 1;
        uint16_t net_lost : 1;      /* the connection is gone */
        uint16_t result : 2;        /* enum duel_result */
        uint16_t battle_step : 8;   /* enum battle_step */
    };
} DuelPhase;

/* actions of the menu: the bit in Menu.actions and the number in Menu.state */
enum menu_action {
    MENU_SUMMON = 0,
    MENU_FLIP_SUMMON = 1,
    MENU_ATTACK = 2,
    MENU_ACTIVATE = 3,
    MENU_SET = 4,
    MENU_TO_DEFENSE = 5,
    MENU_TO_ATTACK = 6,
    MENU_NEXT = 7,                  /* on to the next phase */
    MENU_GIVE_UP = 8,
    MENU_SUMMON_ITSELF = 10,        /* special summon in attack position */
    MENU_SUMMON_ITSELF_DEFENSE = 11,
    MENU_VIEW_PILE = 12,
};
/* the menu of what can be done with a card */
typedef struct Menu {
    uint16_t card;                  /* 0x00  Menu_Card */
    union {
        uint16_t state;             /* 0x02  Menu_State */
        struct {
            uint16_t is_open : 1;
            uint16_t is_picked : 1;
            uint16_t on_table : 1;  /* the menu of the main and battle phases runs */
            uint16_t action : 4;    /* enum menu_action, the one picked */
            uint16_t : 9;
        };
    };
    uint16_t actions;               /* 0x04  Menu_Actions: 1 << enum menu_action */
    uint8_t step;                   /* 0x06  Menu_Cursor, how far the menu is */
    uint8_t do_step;                /* 0x07  how far doing the picked action is */
    uint8_t picks;                  /* 0x08  Menu_Place, counts what was picked for a summon */
    uint8_t player : 1;             /* 0x09 */
    uint8_t place : 7;              /*       enum place */
    uint8_t index;                  /* 0x0a  Menu_Index */
    uint8_t zone;                   /* 0x0b  where the card was put */
    uint8_t serial;                 /* 0x0c  Menu_Serial */
    uint8_t event_step;             /* 0x0d  how far Event_RunNext is, has nothing to do with the menu */
} Menu;
_Static_assert(sizeof(Menu) == 0xe, "Menu");

/* what a player gets asked, the functions Ask_.. behind Question_Run */
enum question {
    QUESTION_DISCARD = 1, QUESTION_DISCARD_COST, QUESTION_DISCARD_RANDOM, QUESTION_RANDOM_HAND_CARD,
    QUESTION_OPPONENTS_HAND_CARD, QUESTION_HAND_CARD, QUESTION_VIEW_OPPONENTS_DECK, QUESTION_TRIBUTE,
    QUESTION_MONSTER_TYPE, QUESTION_ATTRIBUTE, QUESTION_PICK_FROM_LIST, QUESTION_SUMMON_FROM_GRAVE, QUESTION_YES_NO,
    QUESTION_FINISH_FIGHT,
};
typedef struct Question {
    union {
        uint16_t state;             /* 0x00  Question_State */
        struct {
            uint16_t over_net : 1;  /* the other player sits elsewhere */
            uint16_t is_open : 1;
            uint16_t player : 1;    /* who is asked */
            uint16_t what : 6;      /* enum question */
            uint16_t step : 7;
        };
    };
    uint16_t args[8];               /* 0x02  Question_Arg */
    uint16_t results[8];            /* 0x12  Question_Result */
} Question;
_Static_assert(sizeof(Question) == 0x22, "Question");

/* everything that's cleared when a duel begins: the table and whose turn it is */
typedef struct Duel {
    uint16_t next_stamp;            /* 0x0000  Place_NextStamp */
    Player players[2];              /* 0x0004 */
    uint32_t flags;                 /* 0x1a8c  Duel_Flags, bits: enum duel_flag */
    uint32_t leaving;               /* 0x1a90  Place_Leaving, 1 << (player * 16 + place) for cards on their way out */
    uint16_t terrain : 4;           /* 0x1a94  Duel_Terrain */
    uint16_t is_over : 1;
    uint16_t : 11;
    uint16_t unknown;
    uint16_t turn;                  /* 0x1a98  Duel_Turn */
    DuelPhase phase;                /* 0x1a9a  Duel_Phase, Duel_BattleStep */
    uint8_t battle_substep;         /* 0x1a9c  Duel_PhaseStep, inside a battle step */
    uint8_t step;                   /* 0x1a9d  entry of Duel_Steps: begin, turn, finish */
    uint8_t turn_step;              /* 0x1a9e  Duel_TurnStep, entry of Player_TurnSteps or Cpu_TurnSteps: turn start,
                                     *         draw, standby, main, end, turn end */
    uint8_t turn_substep;           /* 0x1a9f  how far that one is */
    uint16_t list_entry : 8;        /* 0x1aa0  Duel_ListState, the entry of a phase's list of effects */
    uint16_t list_step : 7;         /*         how far that entry is */
    uint16_t skip_main2 : 1;
    Menu menu;                      /* 0x1aa2 */
    Question question;              /* 0x1ab0 */
    uint16_t unknown2;
} Duel;
_Static_assert(sizeof(Duel) == 0x1ad4 && offsetof(Duel, flags) == 0x1a8c && offsetof(Duel, phase) == 0x1a9a && offsetof(Duel, menu) == 0x1aa2 && offsetof(Duel, question) == 0x1ab0, "Duel");
#define DUEL (*(Duel *)ADDR(Place_NextStamp))

/* who plays, set up before the duel begins */
typedef union DuelSeats {
    uint16_t word;
    struct {
        uint16_t viewer : 1;        /* the player on this screen */
        uint16_t computer : 2;      /* bit n: the computer plays player n, see IS_COMPUTER */
        uint16_t first : 1;         /* who begins */
        uint16_t result : 2;        /* enum duel_result */
        uint16_t gave_up : 1;
        uint16_t replay : 2;        /* 1: events come from a replay */
        uint16_t replay_over : 1;
        uint16_t : 6;
    };
} DuelSeats;
#define SEATS (*(DuelSeats *)ADDR(Duel_Seats))
#define IS_COMPUTER(player) (SEATS.computer >> ((player) & 31) & 1)
