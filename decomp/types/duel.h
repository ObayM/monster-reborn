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

/* what a card's effect does to another card */
typedef struct Link {
    uint8_t kind;                   /* low 4 bits: 1 an equip card, ... */
    uint8_t value;
} Link;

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
            uint16_t : 10;
        };
    };
    uint16_t value;                 /* 0x08 */
    uint16_t link_count;            /* 0x0a  effects of other cards on this one */
    uint16_t link_from[32];         /* 0x0c  where the card behind each lies: player, place from bit 8 */
    Link links[32];                 /* 0x4c */
    uint32_t state;                 /* 0x8c  flags, see Place_SetFlag */
} Place;
_Static_assert(sizeof(Place) == 0x90 && offsetof(Place, links) == 0x4c && offsetof(Place, state) == 0x8c, "Place");

typedef struct Player {
    uint16_t life;                  /* 0x00 */
    uint16_t unknown2;
    uint8_t hand_count;             /* 0x04 */
    uint8_t deck_count;
    uint8_t grave_count;
    uint8_t fusion_count;
    uint8_t banished_count;         /* 0x08 */
    uint8_t unknown9;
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
            uint16_t index : 6;     /* in the hand or a pile */
            uint16_t part : 2;      /* which of the card's effects */
            uint16_t by_other : 1;  /* the other player uses it */
            uint16_t : 1;
        };
    };
    union {
        uint16_t flags;             /* 0x04 */
        struct {
            uint16_t : 2;
            uint16_t negated : 1;   /* it no longer does anything */
            uint16_t : 2;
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
