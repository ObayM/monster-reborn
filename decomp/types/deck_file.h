/* What DeckStore reads and writes: decks (.ydc), the trunk (.ydt) and replays (.ygr) */
#pragma once
#include "deck_store.h"

/* a Buffer that is either written at the end or read from the front */
typedef struct ByteStream {
    Buffer buffer;              /* 0x00 */
    uint8_t writing;            /* 0x14 */
    uint32_t read_pos;          /* 0x18 */
} ByteStream;
_Static_assert(sizeof(ByteStream) == 0x1c, "ByteStream");

/* one player's deck in memory, Deck_Main is the first */
typedef struct DeckRecord {
    uint16_t main[80];          /* 0x00 */
    uint16_t side[15];          /* 0xa0 */
    uint16_t fusion[15];        /* 0xbe */
    uint16_t main_count;        /* 0xdc */
    uint16_t side_count;        /* 0xde */
    uint16_t fusion_count;      /* 0xe0 */
} DeckRecord;
_Static_assert(sizeof(DeckRecord) == 0xe2, "DeckRecord");
_Static_assert(offsetof(DeckRecord, main_count) == 0xdc, "DeckRecord.main_count");
