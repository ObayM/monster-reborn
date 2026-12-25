#include "../decomp.h"

/* Reads a record header/key from the object's stream (raw or decoded) and updates the stream globals. */

static void stream_direct_44ad50(uint8_t *self, uint8_t *dst, int n) {
    int i;
    for (i = 0; i < n; i++) {
        uint32_t p = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, self, 0x2c) = p + 1;
        uint8_t *base = FIELD(uint8_t *, self, 0x1c);
        dst[i] = base[p];
    }
}

static void stream_decode_44ad50(uint8_t *self, uint8_t *dst, int n) {
    int i;
    for (i = 0; i < n; i++) {
        uint32_t a = FIELD(uint32_t, self, 0x20);
        CALL(Vector_InsertByte, self + 0x18, a, dst + i);
    }
}

/* Compare the null-terminated string at expect against actual; returns 1 when equal. */
static int magic_equal_44ad50(const uint8_t *expect, const uint8_t *actual) {
    for (;;) {
        uint8_t e = *expect;
        uint8_t a = *actual;
        if (e != a) return 0;
        if (e == 0) return 1;
        expect++;
        actual++;
    }
}

/* The YGR replay file: header, settings and both decks. */
GAME_FN(0x44ad50, THISCALL, uint32_t, DeckStore_XferReplay, (uint8_t *self, uint32_t param_2)) {
    uint8_t buf4[4];
    union { uint8_t b[8]; uint32_t w[2]; } buf8;
    uint32_t key;
    uint32_t idx;
    uint8_t *esi;
    int32_t r;
    int32_t v;

    if (FIELD(uint8_t, self, 0x28) == 0) {
        if (FIELD(uint8_t, self, 0x28) == 0) {
            stream_direct_44ad50(self, buf4, 4);
        } else {
            stream_decode_44ad50(self, buf4, 4);
        }
        if (!magic_equal_44ad50((const uint8_t *)STR(0x5db080, "YGR"), buf4)) {
            return 1;
        }
        buf8.b[0] = 1;
        buf8.w[1] = 0;
        if (FIELD(uint8_t, self, 0x28) == 0) {
            stream_direct_44ad50(self, buf8.b, 8);
        } else {
            stream_decode_44ad50(self, buf8.b, 8);
        }
        if ((param_2 & 0xff) == 0) {
            key = RunStamp_Instance;
            if (CALL(CryptHeader_Differs, key, buf8.b) != 0) {
                return 0xa;
            }
        }
    } else {
        if (FIELD(uint8_t, self, 0x28) == 0) {
            stream_direct_44ad50(self, (uint8_t *)STR(0x5db080, "YGR"), 4);
        } else {
            stream_decode_44ad50(self, (uint8_t *)STR(0x5db080, "YGR"), 4);
        }
        key = RunStamp_Instance;
        if (FIELD(uint8_t, self, 0x28) == 0) {
            stream_direct_44ad50(self, (uint8_t *)(key + 4), 8);
        } else {
            stream_decode_44ad50(self, (uint8_t *)(key + 4), 8);
        }
    }

    esi = self + 0x14;
    CALL(ByteBuffer_TransferInt, esi, ADDR(Duel_Version));
    r = (int32_t)CALL(Edition_GetIdBase);
    v = (int32_t)Duel_Version;
    if (v > r) {
        return 2;
    }
    if (v <= 0x3e8) {
        Duel_SetupSeat = 0;
    } else {
        CALL(ByteBuffer_TransferInt, esi, ADDR(Duel_SetupSeat));
    }
    CALL(ByteBuffer_TransferInt, esi, ADDR(Duel_SetupOrder));
    CALL(Stream_XferU32, esi, ADDR(Duel_Seed));

    idx = (Duel_SetupSeat != 0) ? 1u : 0u;
    CALL(Stream_XferDeck, esi, ADDR(Deck_Main) + idx * 0xe2u);
    idx = (Duel_SetupSeat != 1) ? 1u : 0u;
    CALL(Stream_XferDeck, esi, ADDR(Deck_Main) + idx * 0xe2u);
    CALL(Stream_XferReplayEvents, esi, self + 4);

    return 0;
}
