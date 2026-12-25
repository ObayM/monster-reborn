/* The table and the command being carried out */
#pragma once
#include "types/duel.h"

#define SIDE 0xd44   /* bytes per player */
#define COUNT(player, off) GAME_VAR(uint16_t, Player_LifePoints + (off) + ((player) & 1) * SIDE)
#define PLACE(player, place) ((uint8_t *)(uintptr_t)(Place_Card + ((player) & 1) * SIDE + (place) * 0x90))
#define CARD(p) FIELD(uint32_t, p, 0)
#define ID(p) (CARD(p) & 0xfff)

/* the command's arguments (the first one's top bit is the player), its state and the card it's about */
#define ARG(n) GAME_VAR(uint16_t, Event_Current + (n) * 2)
#define PLAYER (ARG(0) >> 15)
#define STATE GAME_VAR(uint32_t, Command_State)
#define STEP (STATE & 0x7f)
#define MOVING GAME_VAR(uint32_t, Moving_Card)
#define END_COMMAND() (STATE &= ~0x4000u)
#define GO_TO_STEP(n) (STATE = (STATE & ~0x7fu) | ((n) & 0x7f))
#define NEXT_STEP() GO_TO_STEP(STATE + 1)

/* a place as the animations take it: player, place, index in a pile, and whether it lies face up */
#define SPOT(player, place, index) (uint16_t)(((player) & 1) | (place) << 1 | ((index) & 0xff) << 6)
#define PILE_SPOT(player, place, index) (uint16_t)(SPOT(player, place, index) | CALL(Card_IsFaceUp, (player) & 1, place, (index) & 0xff) << 15)
static inline uint32_t show_move(uint32_t card, uint16_t from, uint16_t to) { return CALL(Command_ShowCardMove, card & 0xfff, &from, &to); }
/* the card in two of the command's arguments, with its id looked up */
static inline uint32_t card_arg(int n) { uint32_t card = ARG(n + 1) << 16 | ARG(n); return (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff); }

/* a card whose effect is running: 0 its id, 2 its place (player in bit 0, place in bits 1 to 5), 4 flags (4: it no longer counts) */
#define EFFECT_ID(card) FIELD(uint16_t, card, 0)
#define EFFECT_AT(card) FIELD(uint16_t, card, 2)
#define OWNER(card) (EFFECT_AT(card) & 1)
#define KIND(id) (uint16_t)CALL(Card_Kind, id)     /* which card it is, whatever language or picture the id is for */
#define TYPE(id) (uint16_t)CALL(Card_Type, id)     /* 0x15 trap, 0x16 spell */
#define TURN_OF (GAME_VAR(uint8_t, Duel_Phase) & 1)
static inline uint32_t send_message(uint16_t what, uint16_t a, uint16_t b, uint32_t c) { return CALL(Event_Post, what, a, b, c); }
#define SERIAL(card) (((card) >> 24 & 0x7f) << 1 | ((card) >> 12 & 1))   /* tells the copies of a card apart */

/* questions to the player: how far the one being asked has got, and the answer */
#define ASKED (GAME_VAR(uint16_t, Ask_TargetStep) & 0xff)
#define ASK_STEP(n) (GAME_VAR(uint16_t, Ask_TargetStep) = (GAME_VAR(uint16_t, Ask_TargetStep) & 0xff00) | ((n) & 0xff))
#define ANSWER GAME_VAR(uint16_t, Dialog_Answer)
#define CANCELLED (GAME_VAR(uint32_t, Input_Pressed) & 0x102)
#define COMPUTER(player) ((GAME_VAR(uint8_t, Duel_Seats) >> 1 & 3) >> ((player) & 31) & 1)
#define SHOW(text) CALL(Dialog_SetText, text)   /* a message by number, or a string */
#define YES_OR_NO(kind, first) CALL(Dialog_SetKind, kind, first)
/* message number text with a card's name in it */
#define SHOW_NAME(size, text, id) do { char line_[size]; CALL(Format_ExpandString, line_, text, CALL(Card_Name, id)); SHOW(line_); } while (0)
/* what's done at the end of a turn goes in steps too */
#define ENDING (GAME_VAR(uint32_t, Duel_ListState) >> 8 & 0x7f)
#define ENDING_STEP(n) (GAME_VAR(uint16_t, Duel_ListState) = (GAME_VAR(uint16_t, Duel_ListState) & ~0x7f00) | ((n) & 0x7f) << 8)
