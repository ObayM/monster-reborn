#include "../decomp.h"

/* Reads two bytes straight out of the stream's buffer, advancing its read index. */
static void RawRead2_449ef0(uint8_t *stream, uint8_t *dst) {
    uint32_t i;
    for (i = 0; i < 2; i++) {
        uint32_t index = FIELD(uint32_t, stream, 0x18);
        uint8_t *buffer;
        FIELD(uint32_t, stream, 0x18) = index + 1;
        buffer = FIELD(uint8_t *, stream, 0x8);
        dst[i] = buffer[index];
    }
}

/* Moves two bytes either way: into the stream's byte vector, or out of its raw buffer. */
static void Xfer2_449ef0(uint8_t *stream, uint8_t *dst) {
    uint32_t i;
    if (FIELD(uint8_t, stream, 0x14) != 0) {
        for (i = 0; i < 2; i++) {
            CALL(Vector_InsertByte, stream + 4, FIELD(uint32_t, stream, 0xc), dst + i);
        }
    } else {
        RawRead2_449ef0(stream, dst);
    }
}

/* Fills the unused slots of a card list with zeroes. */
static void ZeroTail_449ef0(uint8_t *base, uint32_t from, uint32_t total) {
    uint32_t words = total - from;
    uint8_t *out = base + from * 2;
    uint32_t dwords;
    for (dwords = words >> 1; dwords != 0; dwords--) {
        FIELD(uint32_t, out, 0) = 0;
        out += 4;
    }
    if ((words & 1) != 0) {
        FIELD(uint16_t, out, 0) = 0;
    }
}

/* Reads or writes a deck record: 80 main cards and two lists of 15, each with a 16-bit count. */
GAME_FN(0x449ef0, CDECLCALL, uint32_t, Stream_XferDeck, (uint8_t *stream, uint8_t *deck)) {
    /* the card kind travels through this scratch slot of the original frame, its address is handed to the stream */
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t i, count, kind;

    if (FIELD(uint8_t, stream, 0x14) != 0) {
        /* writing: each card goes out as the kind it stands for */
        CALL(Stream_XferU16, stream, deck + 0xdc);
        count = FIELD(uint16_t, deck, 0xdc);
        if (count > 80) count = 80;
        FIELD(uint16_t, deck, 0xdc) = (uint16_t)count;
        if (count != 0) {
            uint8_t *card = deck;
            uint32_t n = 0;
            do {
                kind = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, card, 0));
                FIELD(uint32_t, frame, 0x18) = kind;
                CALL(Stream_XferU16, stream, frame + 0x18);
                card += 2;
                n++;
                count = FIELD(uint16_t, deck, 0xdc);
            } while ((int32_t)n < (int32_t)count);
        }

        CALL(Stream_XferU16, stream, deck + 0xe0);
        count = FIELD(uint16_t, deck, 0xe0);
        if (count > 15) count = 15;
        FIELD(uint16_t, deck, 0xe0) = (uint16_t)count;
        if (count != 0) {
            uint8_t *card = deck + 0xbe;
            uint32_t n = 0;
            do {
                kind = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, card, 0));
                FIELD(uint32_t, frame, 0x18) = kind;
                CALL(Stream_XferU16, stream, frame + 0x18);
                card += 2;
                n++;
                count = FIELD(uint16_t, deck, 0xe0);
            } while ((int32_t)n < (int32_t)count);
        }

        Xfer2_449ef0(stream, deck + 0xde);
        count = FIELD(uint16_t, deck, 0xde);
        if (count > 15) count = 15;
        FIELD(uint16_t, deck, 0xde) = (uint16_t)count;
        FIELD(uint32_t, frame, 0x1c) = 0;
        if (count != 0) {
            uint8_t *card = deck + 0xa0;
            FIELD(uint32_t, frame, 0x10) = (uint32_t)card;
            do {
                kind = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, card, 0));
                FIELD(uint32_t, frame, 0x18) = kind;
                Xfer2_449ef0(stream, frame + 0x18);
                card += 2;
                FIELD(uint32_t, frame, 0x10) = (uint32_t)card;
                i = FIELD(uint32_t, frame, 0x1c) + 1;
                FIELD(uint32_t, frame, 0x1c) = i;
                count = FIELD(uint16_t, deck, 0xde);
            } while ((int32_t)i < (int32_t)count);
        }
        return (uint32_t)stream;
    }

    /* reading: each kind comes in as two bytes and turns back into a card, then the unused slots are cleared */

    RawRead2_449ef0(stream, deck + 0xdc);
    count = FIELD(uint16_t, deck, 0xdc);
    if (count > 80) count = 80;
    FIELD(uint16_t, deck, 0xdc) = (uint16_t)count;
    FIELD(uint32_t, frame, 0x1c) = 0;
    i = 0;
    if (count != 0) {
        uint8_t *card = deck;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)card;
        do {
            Xfer2_449ef0(stream, frame + 0x18);
            kind = CALL(Card_FromKind, FIELD(uint32_t, frame, 0x18));
            FIELD(uint16_t, card, 0) = (uint16_t)kind;
            card += 2;
            FIELD(uint32_t, frame, 0x10) = (uint32_t)card;
            i = FIELD(uint32_t, frame, 0x1c) + 1;
            FIELD(uint32_t, frame, 0x1c) = i;
            count = FIELD(uint16_t, deck, 0xdc);
        } while ((int32_t)i < (int32_t)count);
    }
    if ((int32_t)i < 80) ZeroTail_449ef0(deck, i, 80);

    Xfer2_449ef0(stream, deck + 0xe0);
    count = FIELD(uint16_t, deck, 0xe0);
    if (count > 15) count = 15;
    FIELD(uint16_t, deck, 0xe0) = (uint16_t)count;
    FIELD(uint32_t, frame, 0x1c) = 0;
    i = 0;
    if (count != 0) {
        uint8_t *card = deck + 0xbe;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)card;
        do {
            Xfer2_449ef0(stream, frame + 0x18);
            kind = CALL(Card_FromKind, FIELD(uint32_t, frame, 0x18));
            FIELD(uint16_t, card, 0) = (uint16_t)kind;
            card += 2;
            FIELD(uint32_t, frame, 0x10) = (uint32_t)card;
            i = FIELD(uint32_t, frame, 0x1c) + 1;
            FIELD(uint32_t, frame, 0x1c) = i;
            count = FIELD(uint16_t, deck, 0xe0);
        } while ((int32_t)i < (int32_t)count);
    }
    if ((int32_t)i < 15) ZeroTail_449ef0(deck + 0xbe, i, 15);

    Xfer2_449ef0(stream, deck + 0xde);
    count = FIELD(uint16_t, deck, 0xde);
    if (count > 15) count = 15;
    FIELD(uint16_t, deck, 0xde) = (uint16_t)count;
    FIELD(uint32_t, frame, 0x1c) = 0;
    i = 0;
    if (count != 0) {
        uint8_t *card = deck + 0xa0;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)card;
        do {
            Xfer2_449ef0(stream, frame + 0x18);
            kind = CALL(Card_FromKind, FIELD(uint32_t, frame, 0x18));
            FIELD(uint16_t, card, 0) = (uint16_t)kind;
            card += 2;
            FIELD(uint32_t, frame, 0x10) = (uint32_t)card;
            i = FIELD(uint32_t, frame, 0x1c) + 1;
            FIELD(uint32_t, frame, 0x1c) = i;
            count = FIELD(uint16_t, deck, 0xde);
        } while ((int32_t)i < (int32_t)count);
    }
    if ((int32_t)i < 15) ZeroTail_449ef0(deck + 0xa0, i, 15);

    return (uint32_t)stream;
}
