#include "../decomp.h"

/* Copies bytes directly from the replay data. */
static void stream_direct(uint8_t *self, uint8_t *dst, int count) {
    int i;
    for (i = 0; i < count; i++) {
        uint32_t pos = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, self, 0x2c) = pos + 1;
        uint8_t *base = FIELD(uint8_t *, self, 0x1c);
        dst[i] = base[pos];
    }
}

/* Copies bytes through the replay stream's decoding vector. */
static void stream_decode(uint8_t *self, uint8_t *dst, int count) {
    int i;
    for (i = 0; i < count; i++) {
        uint32_t pos = FIELD(uint32_t, self, 0x20);
        CALL(Vector_InsertByte, self + 0x18, pos, dst + i);
    }
}

/* Returns 1 when the null-terminated strings at expected and actual are equal. */
static int magic_equal(const uint8_t *expected, const uint8_t *actual) {
    for (;;) {
        uint8_t e = *expected;
        uint8_t a = *actual;
        if (e != a) return 0;
        if (e == 0) return 1;
        expected++;
        actual++;
    }
}

/* The YGR replay file: header, settings and both decks. */
GAME_FN(0x44ad50, THISCALL, uint32_t, DeckStore_XferReplay, (uint8_t *self, uint32_t check_stamp)) {
    uint8_t magic[4];
    union { uint8_t b[8]; uint32_t w[2]; } stamp;
    uint32_t key;
    uint32_t deck_index;
    uint8_t *stream;
    int32_t id_base;
    int32_t version;

    if (FIELD(uint8_t, self, 0x28) == 0) {
        if (FIELD(uint8_t, self, 0x28) == 0) {
            stream_direct(self, magic, 4);
        } else {
            stream_decode(self, magic, 4);
        }
        if (!magic_equal((const uint8_t *)STR(0x5db080, "YGR"), magic)) {
            return 1;
        }
        stamp.b[0] = 1;
        stamp.w[1] = 0;
        if (FIELD(uint8_t, self, 0x28) == 0) {
            stream_direct(self, stamp.b, 8);
        } else {
            stream_decode(self, stamp.b, 8);
        }
        if ((check_stamp & 0xff) == 0) {
            key = RunStamp_Instance;
            if (CALL(CryptHeader_Differs, key, stamp.b) != 0) {
                return 0xa;
            }
        }
    } else {
        if (FIELD(uint8_t, self, 0x28) == 0) {
            stream_direct(self, (uint8_t *)STR(0x5db080, "YGR"), 4);
        } else {
            stream_decode(self, (uint8_t *)STR(0x5db080, "YGR"), 4);
        }
        key = RunStamp_Instance;
        if (FIELD(uint8_t, self, 0x28) == 0) {
            stream_direct(self, (uint8_t *)(key + 4), 8);
        } else {
            stream_decode(self, (uint8_t *)(key + 4), 8);
        }
    }

    stream = self + 0x14;
    CALL(ByteBuffer_TransferInt, stream, ADDR(Duel_Version));
    id_base = (int32_t)CALL(Edition_GetIdBase);
    version = (int32_t)Duel_Version;
    if (version > id_base) {
        return 2;
    }
    if (version <= 1000) {
        Duel_SetupSeat = 0;
    } else {
        CALL(ByteBuffer_TransferInt, stream, ADDR(Duel_SetupSeat));
    }
    CALL(ByteBuffer_TransferInt, stream, ADDR(Duel_SetupOrder));
    CALL(Stream_XferU32, stream, ADDR(Duel_Seed));

    deck_index = (Duel_SetupSeat != 0) ? 1u : 0u;
    CALL(Stream_XferDeck, stream, ADDR(Deck_Main) + deck_index * 0xe2u);
    deck_index = (Duel_SetupSeat != 1) ? 1u : 0u;
    CALL(Stream_XferDeck, stream, ADDR(Deck_Main) + deck_index * 0xe2u);
    CALL(Stream_XferReplayEvents, stream, self + 4);

    return 0;
}
