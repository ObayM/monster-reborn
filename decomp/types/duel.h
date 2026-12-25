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
            uint16_t : 1;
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

/* ---- events ---- */

/* Whatever changes the duel is posted as one of these (player << 15 | number, then up to three arguments), and
 * Event_RunHandler carries them out one by one: it changes the table and shows it. "place" is a place number,
 * "spot" a player with a place from bit 8, "card" the two halves of a Card word (posted with the card's id, kept
 * with its kind). Numbers that are missing are not understood */
enum event_number {
    EVENT_READY_CARDS = 0x01,           /* a turn starts */
    EVENT_CLEAR_TURN_FLAGS = 0x02,      /* a turn ends */
    EVENT_NEXT_TURN = 0x03,
    EVENT_SHOW_RESULT = 0x04,           /* 0 won, 1 lost, 2 draw */
    EVENT_SHOW_EXODIA = 0x05,
    EVENT_SHOW_DESTINY_BOARD = 0x06,
    EVENT_CHAIN_VOICE = 0x07,
    EVENT_LOOK_AT_CARD = 0x08,          /* player, place | index << 8: the picked card of a pile or hand */
    EVENT_SHOW_CHAIN_LINK = 0x0a,       /* where its card lies, number in the chain */
    EVENT_SHOW_RESOLVING_LINK = 0x0b,   /* same, when its effect runs */
    EVENT_SET_DUEL_FLAG = 0x0c,         /* enum duel_flag, on */
    EVENT_SET_PLAYER_FLAG = 0x0d,       /* enum player_flag, on */
    EVENT_SET_PLACE_FLAG = 0x0e,        /* place, enum place_flag, on */
    EVENT_SET_TERRAIN = 0x11,
    EVENT_SHOW_DUEL_START = 0x14,
    EVENT_NO_EQUIPS_TODAY = 0x15,       /* 0x15 to 0x1b set a duel flag */
    EVENT_NO_FIELD_SPELLS_TODAY = 0x16,
    EVENT_NO_LASTING_TRAPS_TODAY = 0x17,
    EVENT_NO_LASTING_SPELLS_TODAY = 0x18,
    EVENT_NO_TRAPS = 0x19,
    EVENT_NO_SPELLS = 0x1a,
    EVENT_NO_EQUIPS = 0x1b,
    EVENT_SHOW_WORKING = 0x1e,          /* kind, how: a kind of card on the table does something */
    EVENT_SHOW_HAND_CARD = 0x1f,        /* kind, index */
    EVENT_SHOW_TOP_CARD = 0x20,         /* kind, place: of a pile */
    EVENT_SHOW_RANDOM_PICK = 0x21,      /* the pointer runs over the hand */
    EVENT_CALCULATE_BATTLE = 0x30,
    EVENT_SHOW_BATTLE = 0x31,           /* damage to player 0, to player 1 */
    EVENT_START_BATTLE = 0x32,
    EVENT_ATTACK = 0x33,                /* place, target's place, its player + 1 */
    EVENT_ATTACK_DIRECTLY = 0x34,       /* place */
    EVENT_MARK_ATTACKED = 0x35,         /* place */
    EVENT_END_BATTLE = 0x37,
    EVENT_START_DAMAGE = 0x38,          /* on to BATTLE_STEP_FLIP_TARGET */
    EVENT_FLIP_EFFECTS = 0x39,          /* on to BATTLE_STEP_FLIP_EFFECTS */
    EVENT_CANCEL_ATTACK_POINTS = 0x3a,  /* the attacker fights with 0 */
    EVENT_NEXT_ATTACK = 0x3b,           /* on to BATTLE_STEP_NEXT */
    EVENT_FIGHTER_LEAVES = 0x3c,        /* .., 0 attacker or 1 target: a beaten monster goes off the table */
    EVENT_GIVE_UP = 0x40,
    EVENT_GAIN_LIFE = 0x42,             /* amount */
    EVENT_LOSE_LIFE = 0x43,             /* amount, 0, 1 for battle damage */
    EVENT_SET_LINK = 0x4d,              /* place | link's index << 8, from, link */
    EVENT_SHOW_DRAW_PHASE = 0x50,       /* 0x50 to 0x55: + enum phase */
    EVENT_SHOW_STANDBY_PHASE = 0x51,
    EVENT_SHOW_MAIN1_PHASE = 0x52,
    EVENT_SHOW_BATTLE_PHASE = 0x53,
    EVENT_SHOW_MAIN2_PHASE = 0x54,
    EVENT_SHOW_END_PHASE = 0x55,
    EVENT_SHOW_ATTACKERS = 0x56,        /* bit n: the monster in place n can attack */
    EVENT_MARK_TRIBUTE = 0x57,          /* place */
    EVENT_SHUFFLE_DECK = 0x60,          /* gets a random seed */
    EVENT_DRAW = 0x61,                  /* how, count */
    EVENT_DISCARD_DECK = 0x62,
    EVENT_BANISH_DECK = 0x63,
    EVENT_DECK_TO_HAND = 0x64,          /* card */
    EVENT_REMOVE_FROM_DECK = 0x65,      /* card */
    EVENT_DECK_TO_PLACE = 0x66,         /* card, place */
    EVENT_DECK_TO_GRAVE = 0x67,         /* card */
    EVENT_DECK_TO_BANISHED = 0x68,      /* card */
    EVENT_ADD_ON_DECK = 0x6a,           /* card */
    EVENT_ADD_UNDER_DECK = 0x6b,        /* card */
    EVENT_BRING_TO_DECK_TOP = 0x6c,
    EVENT_SHOW_CARD_INFO = 0x6e,        /* in the panel at the side */
    EVENT_SHOW_SUMMON = 0x6f,           /* kind, place, how */
    EVENT_SPECIAL_SUMMON = 0x70,
    EVENT_SPECIAL_SUMMON_CARD = 0x71,   /* .., card */
    EVENT_SHOW_EFFECT = 0x72,           /* kind, place */
    EVENT_SHOW_CARD = 0x73,             /* kind */
    EVENT_SHOW_FLIP = 0x75,
    EVENT_PUT_MONSTER = 0x77,           /* .., card */
    EVENT_CLEAR_PLACE = 0x78,           /* place */
    EVENT_DESTROY = 0x79,               /* place | index << 8, how */
    EVENT_PLACE_TO_BANISHED = 0x7b,     /* place */
    EVENT_DESTROY_IN_BATTLE = 0x7c,     /* place */
    EVENT_ADD_TO_GRAVE = 0x7d,          /* card */
    EVENT_ADD_TO_BANISHED = 0x7e,       /* card */
    EVENT_SWITCH_POSITION = 0x7f,       /* place, 1 to turn it over as well */
    EVENT_TURN_OVER = 0x80,             /* place */
    EVENT_PLACE_TO_HAND = 0x81,         /* place */
    EVENT_PLACE_TO_DECK = 0x82,         /* place */
    EVENT_MOVE_TO_PLACE = 0x83,         /* spot, spot */
    EVENT_SWAP_PLACES = 0x85,           /* spot, spot */
    EVENT_ADD_LINK = 0x86,              /* from, place, link */
    EVENT_REMOVE_LINKS = 0x87,          /* place, from, all of them */
    EVENT_SET_VALUE = 0x88,             /* place, value */
    EVENT_SET_COUNTER = 0x8a,           /* place, turns */
    EVENT_COUNT_TURNS = 0x8b,           /* place, how many more */
    EVENT_CLEAR_LINKS = 0x8d,           /* place */
    EVENT_MOVE_CARD = 0x8e,             /* player | place << 1 | serial << 8 of a card in a pile, player | place << 1, how */
    EVENT_MOVE_PLACE_CARD = 0x8f,       /* same for one on the table */
    EVENT_PUT_ON_FIELD = 0x90,          /* same, then face up | defense << 8 */
    EVENT_USE_SET_CARD = 0x91,          /* place: turned up to be used */
    EVENT_MARK_SUMMONED = 0x92,         /* place, how */
    EVENT_SET_EFFECT_READY = 0x94,      /* place, on */
    EVENT_TRIBUTE = 0x95,               /* place */
    EVENT_SET_TURNS_LEFT = 0x97,        /* place, turns */
    EVENT_PUT_SPECIAL_SUMMON = 0xa5,    /* .., card */
    EVENT_SET_CARD = 0xa6,              /* .., card */
    EVENT_PLACE_TO_GRAVE = 0xa7,        /* place */
    EVENT_FLIP_VOICE = 0xad,            /* kind, place */
    EVENT_SHUFFLE_SET_MONSTERS = 0xae,
    EVENT_NEGATE_LAST_LINK = 0xb0,      /* the last effect of the chain */
    EVENT_NEGATE_PLACE = 0xb1,          /* place, on */
    EVENT_LINK_CARD = 0xb2,             /* equip a monster */
    EVENT_HAND_TO_GRAVE = 0xc0,
    EVENT_HAND_TO_BANISHED = 0xc1,
    EVENT_REMOVE_FROM_HAND = 0xc2,      /* card */
    EVENT_HAND_TO_DECK = 0xc3,
    EVENT_SHUFFLE_HAND = 0xc6,          /* seed */
    EVENT_SWAP_HAND_CARDS = 0xc7,
    EVENT_ADD_TO_HAND = 0xcb,           /* card */
    EVENT_HAND_MATERIAL_TO_GRAVE = 0xcc,
    EVENT_HAND_MATERIAL_TO_BANISHED = 0xcd,
    EVENT_HAND_TO_MONSTER = 0xce,       /* kind, index | place << 8, face up | defense << 8 */
    EVENT_HAND_TO_SPELL = 0xcf,         /* kind, index | place << 8, face up */
    EVENT_GRAVE_TO_DECK_TOP = 0xd0,
    EVENT_GRAVE_TO_DECK_BOTTOM = 0xd1,
    EVENT_GRAVE_TO_HAND = 0xd2,         /* card */
    EVENT_REMOVE_FROM_GRAVE = 0xd3,     /* card */
    EVENT_GRAVE_TO_BANISHED = 0xd4,     /* card */
    EVENT_GRAVE_INTO_DECK = 0xd6,
    EVENT_PUT_IN_GRAVE = 0xd7,          /* card */
    EVENT_GRAVE_TO_SPELL = 0xd8,
    EVENT_REMOVE_FROM_FUSION = 0xdc,    /* card */
    EVENT_FUSION_TO_GRAVE = 0xdd,       /* card */
    EVENT_BANISHED_TO_GRAVE = 0xde,     /* card */
    EVENT_SHOW_GRAVE_CARD = 0xdf,       /* kind, serial */
    EVENT_TOSS_COIN = 0xe0,             /* the guess, how it fell, place */
    EVENT_TOSS_COINS = 0xe1,            /* 0, how many heads of three, place */
    EVENT_ROLL_DICE = 0xe4,             /* number */
    EVENT_SHOW_DESTINY_LETTER = 0xe5,
    EVENT_SUMMON_VOICE = 0xe6,          /* kind, 0, how */
    EVENT_FUSION_CARDS = 0xe8,          /* the monster and its materials */
    EVENT_SHOW_FUSION = 0xe9,
    EVENT_CLEAR_BATTLE = 0xea,          /* takes the battle's numbers off the screen */
    /* the tutorial's script, 0xeb to 0xff */
    EVENT_SHOW_TEACHER = 0xeb,
    EVENT_HIDE_TEACHER = 0xec,
    EVENT_SHOW_TEXT = 0xed,
    EVENT_HIDE_TEXT = 0xee,
    EVENT_SHOW_FRAME = 0xef,
    EVENT_HIDE_FRAME = 0xf0,
    EVENT_WAIT = 0xf1,
    EVENT_POINT_AT_CARD = 0xf2,
    EVENT_WAIT_FOR_CARD = 0xf3,         /* until it's clicked */
    EVENT_PUT_CARD = 0xf4,
    EVENT_SHOW_DIALOG = 0xf5,
    EVENT_START_TIMER = 0xf7,
    EVENT_JUMP_IF = 0xf8,               /* the dialog was answered like this */
    EVENT_JUMP = 0xf9,
    EVENT_LABEL = 0xfa,
    EVENT_OPEN_SELECTION = 0xfb,
    EVENT_TAKE_PICKED = 0xfc,
    EVENT_CHANGE_CARD = 0xff,
};
#define EVENT_OF(player, number) ((player) ? 0x8000 | (number) : (number))

typedef struct Event {
    uint16_t number : 12;           /* 0x00  enum event_number */
    uint16_t : 3;
    uint16_t player : 1;
    uint16_t args[3];               /* 0x02 */
} Event;
_Static_assert(sizeof(Event) == 8, "Event");

typedef struct EventList {
    Event current;                  /* 0x000  Event_Current, Event_Arg1 to Event_Arg3 */
    Event waiting[256];             /* 0x008  Event_List */
    uint16_t count;                 /* 0x808  Event_Count */
    uint32_t step : 7;              /* 0x80c  Command_State, of the command being carried out */
    uint32_t counter : 7;
    uint32_t is_busy : 1;           /*        the command wants to run again */
    uint32_t : 17;
    Card moving;                    /* 0x810  Moving_Card */
} EventList;
_Static_assert(sizeof(EventList) == 0x814 && offsetof(EventList, count) == 0x808 && offsetof(EventList, moving) == 0x810, "EventList");
#define EVENTS (*(EventList *)ADDR(Event_Current))

/* ---- the chain ---- */

/* what happened, for Trigger_Post: cards can answer it. Numbers that are missing are not understood */
enum trigger {
    TRIGGER_DRAW_PHASE_OVER = 1,
    TRIGGER_END_PHASE = 3,
    TRIGGER_NORMAL_SUMMON = 5,          /* face up */
    TRIGGER_FLIP_SUMMON = 6,
    TRIGGER_SPECIAL_SUMMON = 7,
    TRIGGER_SET_OR_TURNED = 8,          /* set, turned over or put in the other position */
    TRIGGER_BATTLE_CALCULATED = 0xd,
    TRIGGER_BATTLE_DAMAGE = 0xe,
    TRIGGER_EFFECT_DAMAGE = 0x10,
    TRIGGER_LIFE_GAINED = 0x11,
    TRIGGER_ATTACK = 0x12,
    TRIGGER_TARGET_FLIPPED = 0x13,      /* the attacked monster was face down */
    TRIGGER_DESTROYED_IN_BATTLE = 0x15,
    TRIGGER_BATTLE_ENDS = 0x16,
    TRIGGER_LINKED = 0x1a,              /* a card was equipped or tied to another */
    TRIGGER_DRAWN = 0x1b,
    TRIGGER_LEFT_TABLE = 0x1c,
    TRIGGER_DECK_TO_GRAVE = 0x1d,
    TRIGGER_DISCARDED = 0x1e,
    TRIGGER_HAND_TO_GRAVE = 0x1f,
};

/* the effects being chained, what set them off, and how far everybody is with asking and running them */
typedef struct ChainState {
    Effect waiting[32];             /* 0x000  Waiting_Effects, get their own chain when this one is done */
    Effect links[16];               /* 0x280  Chain_Links */
    uint16_t count;                 /* 0x3c0  Chain_Count */
    uint16_t length;                /* 0x3c2  Chain_Length */
    uint16_t waiting_count;         /* 0x3c4  Waiting_Count */
    uint16_t is_building : 1;       /* 0x3c6  Chain_BuildState, Chain_Build asks costs and targets */
    uint16_t build_step : 7;
    uint16_t build_index : 8;       /*        the link it's at */
    uint16_t is_resolving : 1;      /* 0x3c8  Chain_ResolveState, Chain_Resolve runs the effects from the last to the first */
    uint16_t resolve_step : 7;
    uint16_t : 8;
    uint8_t run_step;               /* 0x3ca  Ask_RunStep, how far the running effect (Run_..) is */
    uint8_t run_count;              /* 0x3cb  Ask_RunCount */
    uint16_t cost_step;             /* 0x3cc  Ask_CostStep, same for Cost_.. */
    uint8_t target_step;            /* 0x3ce  Ask_TargetStep, same for Ask_.. */
    uint8_t unknown3cf;
    uint16_t run_card;              /* 0x3d0  Run_Card */
    uint16_t unknown3d2;
    uint16_t trigger_holds : 8;     /* 0x3d4  Trigger_State, Trigger_Hold without a Trigger_Release yet */
    uint16_t trigger_count : 7;
    uint16_t triggers_off : 1;
    uint8_t trigger_kinds[16];      /* 0x3d6  Trigger_Kinds, enum trigger */
    uint16_t unknown3e6;
    uint32_t trigger_places[16];    /* 0x3e8  Trigger_Places, more about each, depends on the kind */
    uint16_t ask_player_step : 5;   /* 0x428  Chain_AskState, step of Chain_AskPlayer */
    uint16_t ask_triggered_step : 6;    /*    step of Chain_AskTriggered */
    uint16_t asked_player : 1;
    uint16_t turn_player : 1;
    uint16_t is_asking : 1;
    uint16_t was_used : 1;          /*        a card was used */
    uint16_t : 1;
    uint16_t ask_step : 7;          /* 0x42a  Chain_AskStep, of Chain_Ask */
    uint16_t answers_card : 1;      /*        asks for an answer to a card, not to something that happened */
    uint16_t : 8;
    Effect unknown42c;
    Effect trigger_answer;          /* 0x440  made up to try which cards fit */
    Effect answer;                  /* 0x454  Chain_AnswerCard */
    Effect answered;                /* 0x468  Chain_AnsweredCard */
    uint32_t discards_left;         /* 0x47c  Discard_Left */
    uint16_t fusion_needed[3];      /* 0x480  Fusion_Needed */
    uint16_t fusion_chosen[3];      /* 0x486  Fusion_Chosen */
} ChainState;
_Static_assert(sizeof(ChainState) == 0x48c && offsetof(ChainState, count) == 0x3c0 && offsetof(ChainState, run_card) == 0x3d0 && offsetof(ChainState, trigger_places) == 0x3e8 && offsetof(ChainState, answer) == 0x454 && offsetof(ChainState, fusion_needed) == 0x480, "ChainState");
#define CHAIN_STATE (*(ChainState *)ADDR(Waiting_Effects))

/* ---- battle ---- */

/* one side of a fight, a copy that stays when the monster is gone */
typedef struct Fighter {
    union {
        uint16_t flags;             /* 0x00 */
        struct {
            uint16_t player : 1;
            uint16_t place : 3;
            uint16_t is_destroyed : 1;
            uint16_t in_defense : 1;
            uint16_t reflects : 1;      /* the damage goes to the other player */
            uint16_t own_damage : 1;    /* the damage comes from this player's own card */
            uint16_t serial : 8;
        };
    };
    uint16_t card;                  /* 0x02 */
    int32_t attack;                 /* 0x04 */
    int32_t defense;                /* 0x08 */
    uint32_t damage;                /* 0x0c  what its player loses */
} Fighter;
_Static_assert(sizeof(Fighter) == 0x10, "Fighter");

typedef struct Battle {
    union {
        uint16_t state;             /* 0x000  Battle_State */
        struct {
            uint16_t attacker : 1;  /* the attacking player */
            uint16_t defender : 1;  /* the other one */
            uint16_t is_direct : 1; /* at the player, not at a monster */
            uint16_t is_paid : 1;   /* the attacker paid for its attack */
            uint16_t costs_done : 1;    /* the other cards that make attacks cost something, too */
            uint16_t zero_attack : 1;   /* the attacker fights with 0 */
            uint16_t by_effect : 1; /* carried on from an effect, Battle_FinishFight */
            uint16_t new_target : 1;    /* the target has to be picked again */
            uint16_t attacker_place : 3;
            uint16_t target_place : 3;
            uint16_t : 2;
        };
    };
    uint16_t flipped_card;          /* 0x002  Battle_FlippedCard */
    Fighter fighters[2];            /* 0x004  Battle_Fighters, by player number */
    Place attacker_copy;            /* 0x024  Battle_AttackerCard, the monster as it was when the fight began */
    Place target_copy;              /* 0x0b4  Battle_TargetCard */
    uint8_t monster_count;          /* 0x144  Battle_TargetCount, the defender's monsters */
    uint8_t target_count;           /* 0x145  how many of them can be attacked */
    uint16_t attacker_serial;       /* 0x146  Battle_AttackerSerial */
    uint16_t target_serial;         /* 0x148  Battle_TargetSerial */
    uint16_t unknown;
} Battle;
_Static_assert(sizeof(Battle) == 0x14c && offsetof(Battle, target_copy) == 0xb4 && offsetof(Battle, attacker_serial) == 0x146, "Battle");
#define BATTLE (*(Battle *)ADDR(Battle_State))

/* ---- summoning ---- */

enum summon_kind {
    SUMMON_NORMAL = 1, SUMMON_NORMAL_ASK = 2, SUMMON_FLIP = 3, SUMMON_SPECIAL = 4, SUMMON_SPECIAL_ASK = 5, SUMMON_ITSELF = 6,
};  /* the ones with ASK let the player choose the position */
/* bits of Summon.how */
enum summon_how { HOW_PROPERLY = 1, HOW_NORMAL = 2, HOW_SPECIAL = 4, HOW_FROM_GRAVE = 0x20 };

typedef struct Summon {
    union {
        uint32_t target;            /* 0x00  Summon_Target */
        struct {
            uint32_t player : 1;
            uint32_t place : 5;     /* where the monster goes */
            uint32_t from : 8;      /* index in the hand. Special summons: the pile in the low 4 bits */
            uint32_t face_up : 1;
            uint32_t defense : 1;
            uint32_t tribute1 : 3;  /* places of up to three tributes */
            uint32_t tribute2 : 3;
            uint32_t tribute3 : 3;
            uint32_t tributes : 3;  /* bit n: tribute n is given */
            uint32_t tribute_players : 3;   /* bit n: whose monster tribute n is */
            uint32_t : 1;
        };
    };
    uint16_t card;                  /* 0x04  Summon_Card */
    uint16_t unknown6;
    Card copy;                      /* 0x08  Summon_CardCopy */
    uint16_t how;                   /* 0x0c  Summon_How, enum summon_how */
    union {
        uint16_t state;             /* 0x0e  Summon_State */
        struct {
            uint16_t is_running : 1;
            uint16_t over_net : 1;  /* the other player's screen has to finish it, too */
            uint16_t kind : 3;      /* enum summon_kind */
            uint16_t step : 7;
            uint16_t : 4;
        };
    };
    uint16_t negate_step;           /* 0x10  Summon_NegateStep */
    uint16_t was_defense;           /* 0x12  Summon_WasDefense */
} Summon;
_Static_assert(sizeof(Summon) == 0x14 && offsetof(Summon, how) == 0xc, "Summon");
#define SUMMON (*(Summon *)ADDR(Summon_Target))

/* ---- input and dialogs ---- */

/* bits of Input_Pressed and Input_Held */
enum input {
    INPUT_CONFIRM_KEY = 1,
    INPUT_CANCEL_KEY = 2,
    INPUT_SPACE = 8,
    INPUT_RIGHT = 0x10,
    INPUT_LEFT = 0x20,
    INPUT_UP = 0x40,
    INPUT_DOWN = 0x80,
    INPUT_RIGHT_CLICK = 0x100,
    INPUT_CLICK = 0x200,
    INPUT_NEXT_ACTION = 0x400,      /* the next action of the menu */
    INPUT_CONFIRM = INPUT_CLICK | INPUT_CONFIRM_KEY,
    INPUT_CANCEL = INPUT_RIGHT_CLICK | INPUT_CANCEL_KEY,
};

/* Dialog_SetKind(kind, param). The answer is Dialog_Answer */
enum dialog_kind {
    DIALOG_MESSAGE = 0,
    DIALOG_YES_NO = 1,              /* param: which one is marked at first */
    DIALOG_TWO_CHOICES = 2,         /* the text's last lines are the choices */
    DIALOG_THREE_CHOICES = 3,
    DIALOG_MONSTER_TYPE = 4,
    DIALOG_ATTRIBUTES = 5,          /* param: how many, from bit 8 which are allowed */
    DIALOG_POSITION = 6,            /* param: the monster's kind */
    DIALOG_COIN = 7,
    DIALOG_DISCARD = 8,
    DIALOG_RITUAL_LEVELS = 9,
};

/* the card the pointer is on */
typedef struct CursorSpot {
    uint32_t player;
    int32_t place;                  /* enum place, only 0 and 5 for the rows, index is the place in the row */
    int32_t index;
} CursorSpot;
typedef struct Cursor {
    uint32_t moved;                 /* 0x00  bit 0: the keys moved it */
    CursorSpot now;                 /* 0x04  Cursor_Player, Cursor_Place, Cursor_Index */
    CursorSpot wanted;              /* 0x10  set by Cursor_Set */
    CursorSpot old;                 /* 0x1c  Cursor_OldPlayer, Cursor_OldPlace, Cursor_OldIndex */
    uint32_t unknown[3];            /* 0x28  not the cursor's, belongs to a card on its way */
} Cursor;
_Static_assert(sizeof(Cursor) == 0x34 && offsetof(Cursor, old) == 0x1c, "Cursor");

/* what the player may click on, for Pick_ClickedOn: these for himself, << 16 for the other player */
enum pick {
    PICK_HAND = 1,
    PICK_SET_SPELL = 2,
    PICK_SPELL = 4,
    PICK_TRAP = 8,
    PICK_SET_MONSTER = 0x10,
    PICK_MONSTER = 0x20,
    PICK_IN_ATTACK = 0x40,
    PICK_IN_DEFENSE = 0x80,
};

/* the list of cards to pick from, filled by Selection_Build */
typedef struct Selection {
    uint16_t player : 1;            /* 0x000 */
    uint16_t why : 15;              /*        what the cards are picked for */
    uint16_t picked;                /* 0x002  Selection_Picked */
    Card cards[128];                /* 0x004  Selection_Cards */
    struct {
        uint8_t reason;             /* what it was offered for: where it comes from, or what it would be */
        uint8_t number;             /* when it was picked, 0 not at all */
    } marks[128];                   /* 0x204  Selection_Marks */
    uint16_t count;                 /* 0x304  Selection_Count */
    uint16_t unknown306;
} Selection;
_Static_assert(sizeof(Selection) == 0x308 && offsetof(Selection, marks) == 0x204, "Selection");
#define CURSOR (*(Cursor *)(ADDR(Cursor_Player) - 4))
#define SELECTION (*(Selection *)(ADDR(Selection_Picked) - 2))

/* ---- the computer player ---- */

/* what the computer does in its main and battle phases, the functions Cpu_Step.. */
enum cpu_step {
    CPU_STEP_SHOW_MAIN, CPU_STEP_PLAY_FIRST, CPU_STEP_MAIN, CPU_STEP_PREPARE_BATTLE, CPU_STEP_BATTLE, CPU_STEP_SUMMON,
    CPU_STEP_POSITIONS, CPU_STEP_SET_CARDS,
};
/* an attack the computer thinks about */
typedef struct CpuAttack {
    union {
        uint16_t word;              /* 0x00 */
        struct {
            uint16_t : 1;
            uint16_t is_direct : 1;
            uint16_t is_found : 1;
            uint16_t is_good : 1;   /* worth it */
            uint16_t attacker : 3;  /* place */
            uint16_t target : 3;    /* place */
            uint16_t loses_attacker : 1;
            uint16_t beats_target : 1;
            uint16_t : 4;
        };
    };
    int16_t gain;                   /* 0x02  how much life it's worth */
} CpuAttack;
_Static_assert(sizeof(CpuAttack) == 4, "CpuAttack");

typedef struct CpuPlan {
    uint8_t step;                   /* 0x00  Cpu_MainStep, enum cpu_step */
    uint8_t position_place;         /* 0x01  the place Cpu_StepPositions and others are at */
    uint8_t substep;                /* 0x02  Cpu_SubStep */
    uint8_t unknown3;
    uint16_t graverobber_pick;      /* 0x04  Cpu_GraverobberPick */
    CpuAttack attack;               /* 0x06  Cpu_Attack, Cpu_AttackGain */
    uint16_t battle_losses;         /* 0x0a  Cpu_BattleLosses */
    uint16_t will_attack;           /* 0x0c  who attacked when the battle was played out in thought */
    uint16_t saved_can_attack;      /* 0x0e  the table before that, put back by Cpu_RestoreField */
    uint16_t saved_has_attacked;    /* 0x10 */
    uint16_t unknown12;
    Place saved_monsters[2][5];     /* 0x14 */
} CpuPlan;
_Static_assert(sizeof(CpuPlan) == 0x5b4 && offsetof(CpuPlan, saved_monsters) == 0x14, "CpuPlan");
#define CPU_PLAN (*(CpuPlan *)ADDR(Cpu_MainStep))

/* ---- the other player's computer ---- */

/* the first word of a message, what follows is in the comments */
enum net_message {
    NET_ERROR = 0xef00,
    NET_NONE = 0xf000,
    NET_RESULT = 0xf002,
    NET_RESULT_SEEN = 0xf003,
    NET_DECK = 0xf004,              /* counts of both decks, then the cards */
    NET_SEED = 0xf005,              /* for the random numbers */
    NET_CHAT = 0xf006,
    NET_EVENT = 0xf041,             /* Event */
    NET_EVENT_DONE = 0xf042,
    NET_ASK_TRIGGERED = 0xf051,     /* do you want to answer what happened? */
    NET_NO_TRIGGERED = 0xf052,
    NET_TRIGGERED = 0xf053,
    NET_ASK_CHAIN = 0xf054,         /* do you want to answer this card? */
    NET_NO_CHAIN = 0xf055,
    NET_CHAINED = 0xf056,
    NET_TRIGGER = 0xf057,           /* arguments of Trigger_Post */
    NET_TRIGGER_HOLD = 0xf058,      /* 1 Trigger_Hold, 0 Trigger_Release */
    NET_TRIGGER_LIST = 0xf059,      /* all of them */
    NET_SUMMON = 0xf05a,            /* Summon */
    NET_SUMMON_DONE = 0xf05b,
    NET_RUN_EFFECT = 0xf071,        /* its number in the chain, Effect, the one it answers */
    NET_CHAIN_ADD = 0xf072,         /* arguments of Chain_Add */
    NET_EFFECT_DONE = 0xf073,       /* the last two links */
    NET_ASK_TARGET = 0xf081,
    NET_TARGET = 0xf082,
    NET_ASK_COST = 0xf091,
    NET_COST = 0xf092,
    NET_QUESTION = 0xf0a1,          /* Question */
    NET_ANSWER = 0xf0a2,
};

typedef struct NetState {
    uint16_t message;               /* 0x000  Net_Message, enum net_message */
    uint8_t data[0x1fe];            /* 0x002 */
    uint16_t outgoing;              /* 0x200  Net_Outgoing */
    uint8_t outgoing_data[0xfe];    /* 0x202 */
    union {
        uint32_t pending;           /* 0x300  Pending_Questions */
        struct {
            uint32_t exchange_step : 3;     /* of Net_ExchangeDecks */
            uint32_t deck_came : 1;
            uint32_t seed_came : 1;
            uint32_t other_finished : 1;
            uint32_t summon_done : 1;
            uint32_t event_came : 1;        /* to be run */
            uint32_t event_done : 1;        /* the other side ran ours */
            uint32_t chain_asked : 1;
            uint32_t chain_answered : 1;
            uint32_t : 3;
            uint32_t question_answered : 1;
            uint32_t target_asked : 1;
            uint32_t target_answered : 1;
            uint32_t cost_asked : 1;
            uint32_t cost_answered : 1;
            uint32_t effect_came : 1;       /* to be run */
            uint32_t effect_done : 1;
            uint32_t unanswered : 4;        /* messages, see Net_CountUnanswered */
            uint32_t : 7;
        };
    };
    Effect card;                    /* 0x304  Pending_Card */
    Effect cause;                   /* 0x318  Pending_Cause, the effect it answers */
    Event event;                    /* 0x32c  Net_Event */
    uint8_t event_step;             /* 0x334  Net_EventStep */
    uint8_t cost_step;              /* 0x335  Pending_CostStep */
    uint8_t target_step;            /* 0x336  Pending_TargetStep */
    uint8_t run_step;               /* 0x337  Pending_RunStep */
    uint16_t has_cause : 1;         /* 0x338  Pending_HasCause */
    uint16_t link_number : 7;       /*        the effect's number in the chain */
    uint16_t : 8;
    uint16_t unknown33a;
} NetState;
_Static_assert(sizeof(NetState) == 0x33c && offsetof(NetState, pending) == 0x300 && offsetof(NetState, event) == 0x32c, "NetState");
#define NET (*(NetState *)ADDR(Net_Message))
