/* Events: everything that happens in a duel is posted as one, carried out in steps and sent to the other computer */
#pragma once
#include "duel.h"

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
    uint16_t : 16;
    uint32_t step : 7;              /* 0x80c  Command_State, of the command being carried out */
    uint32_t counter : 7;
    uint32_t is_busy : 1;           /*        the command wants to run again */
    uint32_t : 17;
    Card moving;                    /* 0x810  Moving_Card */
} EventList;
_Static_assert(sizeof(EventList) == 0x814 && offsetof(EventList, count) == 0x808 && offsetof(EventList, moving) == 0x810, "EventList");
#define EVENTS (*(EventList *)ADDR(Event_Current))
