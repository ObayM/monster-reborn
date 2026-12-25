#include "../types/deck_file.h"

/* the slots of the original stack frame the loops keep their state in, the stream gets the address of kind */
typedef struct DeckXferFrame {
    uint8_t unused_00[0x10];
    uint16_t *card;             /* 0x10 */
    uint32_t unused_14;
    uint32_t kind;              /* 0x18 */
    int32_t index;              /* 0x1c */
} DeckXferFrame;

/* two bytes out of the stream's buffer */
static void Stream_ReadRaw(ByteStream *stream, uint8_t *dst)
{
    for (uint32_t i = 0; i < 2; i++) {
        uint32_t at = stream->read_pos;
        stream->read_pos = at + 1;
        dst[i] = stream->buffer.data[at];
    }
}

/* two bytes either way: onto the end of the buffer, or out of it */
static void Stream_Xfer2(ByteStream *stream, uint8_t *bytes)
{
    if (stream->writing) {
        for (uint32_t i = 0; i < 2; i++)
            CALL(Vector_InsertByte, (uint8_t *)stream + 4, stream->buffer.length, bytes + i);
    } else {
        Stream_ReadRaw(stream, bytes);
    }
}

/* clears the slots of a card list from the first unused one on */
static void Cards_ClearTail(uint16_t *cards, uint32_t from, uint32_t room)
{
    uint32_t left = room - from;
    uint8_t *out = (uint8_t *)cards + from * 2;
    for (uint32_t pairs = left >> 1; pairs != 0; pairs--) {
        FIELD(uint32_t, out, 0) = 0;
        out += 4;
    }
    if (left & 1)
        FIELD(uint16_t, out, 0) = 0;
}

/* Reads or writes a deck record. */
GAME_FN(0x449ef0, CDECLCALL, uint32_t, Stream_XferDeck, (ByteStream *stream, DeckRecord *deck)) {
    DeckXferFrame *frame = (DeckXferFrame *)guest_frame();
    uint32_t count;

    if (stream->writing) {
        /* each card goes out as the kind it stands for */
        CALL(Stream_XferU16, stream, &deck->main_count);
        count = deck->main_count;
        if (count > 80)
            count = 80;
        deck->main_count = count;
        for (int32_t i = 0; i < deck->main_count; i++) {
            frame->kind = CALL(Card_Kind, deck->main[i]);
            CALL(Stream_XferU16, stream, &frame->kind);
        }

        CALL(Stream_XferU16, stream, &deck->fusion_count);
        count = deck->fusion_count;
        if (count > 15)
            count = 15;
        deck->fusion_count = count;
        for (int32_t i = 0; i < deck->fusion_count; i++) {
            frame->kind = CALL(Card_Kind, deck->fusion[i]);
            CALL(Stream_XferU16, stream, &frame->kind);
        }

        Stream_Xfer2(stream, (uint8_t *)&deck->side_count);
        count = deck->side_count;
        if (count > 15)
            count = 15;
        deck->side_count = count;
        frame->index = 0;
        if (count != 0) {
            uint16_t *card = deck->side;
            int32_t i;
            frame->card = card;
            do {
                frame->kind = CALL(Card_Kind, *card);
                Stream_Xfer2(stream, (uint8_t *)&frame->kind);
                card++;
                frame->card = card;
                i = frame->index + 1;
                frame->index = i;
            } while (i < deck->side_count);
        }
        return (uint32_t)stream;
    }

    /* each card comes in as its kind and turns back into a card, the unused slots are cleared */
    int32_t i;
    Stream_ReadRaw(stream, (uint8_t *)&deck->main_count);
    count = deck->main_count;
    if (count > 80)
        count = 80;
    deck->main_count = count;
    frame->index = 0;
    i = 0;
    if (count != 0) {
        uint16_t *card = deck->main;
        frame->card = card;
        do {
            Stream_Xfer2(stream, (uint8_t *)&frame->kind);
            *card = CALL(Card_FromKind, frame->kind);
            card++;
            frame->card = card;
            i = frame->index + 1;
            frame->index = i;
        } while (i < deck->main_count);
    }
    if (i < 80)
        Cards_ClearTail(deck->main, i, 80);

    Stream_Xfer2(stream, (uint8_t *)&deck->fusion_count);
    count = deck->fusion_count;
    if (count > 15)
        count = 15;
    deck->fusion_count = count;
    frame->index = 0;
    i = 0;
    if (count != 0) {
        uint16_t *card = deck->fusion;
        frame->card = card;
        do {
            Stream_Xfer2(stream, (uint8_t *)&frame->kind);
            *card = CALL(Card_FromKind, frame->kind);
            card++;
            frame->card = card;
            i = frame->index + 1;
            frame->index = i;
        } while (i < deck->fusion_count);
    }
    if (i < 15)
        Cards_ClearTail(deck->fusion, i, 15);

    Stream_Xfer2(stream, (uint8_t *)&deck->side_count);
    count = deck->side_count;
    if (count > 15)
        count = 15;
    deck->side_count = count;
    frame->index = 0;
    i = 0;
    if (count != 0) {
        uint16_t *card = deck->side;
        frame->card = card;
        do {
            Stream_Xfer2(stream, (uint8_t *)&frame->kind);
            *card = CALL(Card_FromKind, frame->kind);
            card++;
            frame->card = card;
            i = frame->index + 1;
            frame->index = i;
        } while (i < deck->side_count);
    }
    if (i < 15)
        Cards_ClearTail(deck->side, i, 15);

    return (uint32_t)stream;
}
