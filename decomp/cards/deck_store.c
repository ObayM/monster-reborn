/* Deck files, trunk, replays and the byte stream they use */
#include "../types/deck_file.h"

GAME_EMPTY_INIT(0x449d20, DeckStore_StaticInit)

/* Appends a heap copy of an 8-byte replay event to the deck store's replay list. */
GAME_FN(0x449d50, CDECLCALL, void, Replay_AddEvent, (uint32_t *event)) {
    SharedRef ref;
    uint32_t *copy = (uint32_t *)CALL(Mem_Alloc, 8);

    if (copy) {
        copy[0] = event[0];
        copy[1] = event[1];
    }

    ref.vtbl = ADDR(ReplayEventRef_Vtable);
    ref.obj = copy;
    ref.next = &ref;
    ref.prev = &ref;

    DeckStore *store = DeckStore_Instance;
    CALL(Vector_InsertReplayEvents, &store->entries, store->entries.last, 1, &ref);

    ref.vtbl = ADDR(ReplayEventRef_Vtable);
    if (ref.next) {
        if (ref.next != &ref) {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        } else if (ref.obj) {
            CALL(Mem_Free, ref.obj);
        }
    }
}

GAME_FN(0x449df0, CDECLCALL, uint32_t, Replay_GetEvent, (void)) {
    void *event = FIELD(void *, DeckStore_Instance, 0x30);
    return FIELD(uint32_t, event, 0x04);
}

GAME_FN(0x449e00, CDECLCALL, uint32_t, Replay_Advance, (void)) {
    DeckStore *store = DeckStore_Instance;
    FIELD(uint32_t, store, 0x30) += 0x10;
    return (uint32_t)store;
}

GAME_FN(0x449e10, CDECLCALL, void, Replay_Rewind, (void)) {
    DeckStore *store = DeckStore_Instance;
    FIELD(uint32_t, store, 0x30) = (uint32_t)store->entries.first;
}

GAME_FN(0x449e20, CDECLCALL, uint32_t, Replay_AtEnd, (void)) {
    DeckStore *store = DeckStore_Instance;
    return FIELD(uint32_t, store, 0x30) == (uint32_t)store->entries.last;
}

typedef struct StrBuf16 {
    uint32_t flags;     /* 0x00 low byte is (uint8_t)path; upper 3 bytes are unwritten stack padding (zero) */
    char *data;         /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} StrBuf16;
_Static_assert(offsetof(StrBuf16, flags) == 0 &&
               offsetof(StrBuf16, data) == 4 &&
               offsetof(StrBuf16, len) == 8 &&
               offsetof(StrBuf16, cap) == 0xc &&
               sizeof(StrBuf16) == 0x10, "StrBuf16");

/* Opens the trunk in the given folder. */
GAME_FN(0x449e40, CDECLCALL, uint32_t, DeckStore_OpenTrunkIn, (char *path)) {
    StrBuf16 text;
    uint32_t len;
    uint32_t result;

    text.flags = (uint32_t)(uint8_t)(uint32_t)path;

    len = 0;
    while (path[len] != '\0')
        len++;

    text.data = NULL;
    text.len = 0;
    text.cap = 0;

    if ((CALL(String_Reserve, &text, len, 1) & 0xff) != 0) {
        char *dst = text.data;
        const char *src = path;
        uint32_t i;

        for (i = len >> 2; i != 0; i--) {
            *(uint32_t *)dst = *(const uint32_t *)src;
            src += 4;
            dst += 4;
        }
        for (i = len & 3; i != 0; i--) {
            *dst++ = *src++;
        }

        text.len = len;
        text.data[len] = '\0';
    }

    result = CALL(DeckStore_OpenTrunk, (uint32_t)DeckStore_Instance, &text);

    if (text.data != NULL) {
        uint8_t ref = ((uint8_t *)text.data)[-1];
        if (ref != 0 && ref != 0xff) {
            ((uint8_t *)text.data)[-1] = (uint8_t)(ref - 1);
            return result;
        }
        CALL(Mem_Free, (uint8_t *)text.data - 1);
    }

    return result;
}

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

typedef struct StreamBuf {
    uint8_t pad[4];
    Vector bytes;           /* 0x04  the buffered bytes, appended when writing */
    uint8_t writing;        /* 0x14  non-zero while the stream records instead of plays back */
    uint32_t read_pos;      /* 0x18  next byte to hand out when reading */
} StreamBuf;
_Static_assert(sizeof(StreamBuf) == 0x1c, "StreamBuf");

/* writes the replay event list into the stream, or reads it back and replays the events */
GAME_FN(0x44a3d0, CDECLCALL, uint32_t, Stream_XferReplayEvents, (StreamBuf *self, Vector *list))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if (self->writing) {
        uint8_t *first = list->first;
        uint32_t count = 0;

        if (first)
            count = (uint32_t)((int32_t)(list->last - first) >> 4);
        FIELD(uint32_t, frame, 0x2c) = count;
        CALL(ByteBuffer_TransferInt, self, frame + 0x2c);

        SharedRef *cur = (SharedRef *)list->first;
        SharedRef *end = (SharedRef *)list->last;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)(uintptr_t)cur;
        while (cur != end) {
            uint8_t *data = cur->obj;

            if (self->writing) {
                for (uint32_t i = 0; i < 8; i++)
                    CALL(Vector_InsertByte, &self->bytes, self->bytes.last, data + i);
            } else {
                for (uint32_t i = 0; (int32_t)i < 8; i++) {
                    uint32_t index = self->read_pos;
                    self->read_pos = index + 1;
                    uint8_t *src = self->bytes.first;
                    data[i] = src[index];
                }
            }

            end = (SharedRef *)list->last;
            cur++;
            FIELD(uint32_t, frame, 0x10) = (uint32_t)(uintptr_t)cur;
        }
    } else {
        CALL(ByteBuffer_TransferInt, self, frame + 0x10);

        uint8_t *first = list->first;
        uint8_t *last = list->last;
        CALL(Vector_DestroyRefs, first, last);
        list->last = first;

        for (int32_t k = 0; k < (int32_t)FIELD(uint32_t, frame, 0x10); k++) {
            if (self->writing) {
                for (uint32_t i = 0; i < 8; i++)
                    CALL(Vector_InsertByte, &self->bytes, self->bytes.last, frame + 0x14 + i);
            } else {
                for (uint32_t i = 0; (int32_t)i < 8; i++) {
                    uint32_t index = self->read_pos;
                    self->read_pos = index + 1;
                    uint8_t *src = self->bytes.first;
                    frame[0x14 + i] = src[index];
                }
            }

            CALL(Replay_AddEvent, (uint32_t *)(frame + 0x14));
        }
    }
    return (uint32_t)(uintptr_t)self;
}

/* Version stamp and my deck from the stream. */
GAME_FN(0x44a550, THISCALL, uint32_t, DeckStore_ReadMyDeck, (DeckStore *self, uint32_t skip)) {
    if (FIELD(uint8_t, self, 0x28) == 0) {
        uint8_t buf[8];
        buf[0] = 1;
        FIELD(uint32_t, buf, 4) = 0;
        uint32_t *cursor = &FIELD(uint32_t, self, 0x2c);
        for (int i = 0; i < 8; i++)
            buf[i] = self->buffer.data[(*cursor)++];
        if ((uint8_t)skip == 0 && CALL(CryptHeader_Differs, RunStamp_Instance, buf) != 0)
            return 10;
    } else {
        uint8_t *stamp = (uint8_t *)(RunStamp_Instance + 4);
        for (int i = 0; i < 8; i++)
            CALL(Vector_InsertByte, &self->buffer.flag, self->buffer.length, stamp + i);
    }
    CALL(Stream_XferDeck, &self->buffer, ADDR(Deck_Main));
    if (FIELD(uint8_t, self, 0x28) == 0 && CALL(Deck_RemoveForbidden) != 0)
        return 0xb;
    return 0;
}

/* Removes the cards a deck list may not contain, pulling the last cards forward. */
static void PruneForbidden(uint16_t *cards, uint16_t *count)
{
    for (int i = 0; i < *count; i++) {
        if (CALL(Card_GetLimit, cards[i]) == 0) {
            uint16_t last = --*count;
            cards[i] = cards[last];
        }
    }
}

/* Opponent's deck from the stream, then forbidden cards dropped from the deck lists. */
GAME_FN(0x44a690, THISCALL, uint32_t, DeckStore_ReadOpponentDeck, (DeckStore *self)) {
    if (FIELD(uint8_t, self, 0x28) != 0) {
        uint8_t *stamp = (uint8_t *)(RunStamp_Instance + 4);
        for (int i = 0; i < 8; i++)
            CALL(Vector_InsertByte, &self->buffer.flag, self->buffer.length, stamp + i);
    } else {
        uint8_t buf[8];
        buf[0] = 1;
        FIELD(uint32_t, buf, 4) = 0;
        uint32_t *cursor = &FIELD(uint32_t, self, 0x2c);
        for (int i = 0; i < 8; i++)
            buf[i] = self->buffer.data[(*cursor)++];
    }
    CALL(Stream_XferDeck, &self->buffer, ADDR(Deck_Opponent));
    if (FIELD(uint8_t, self, 0x28) == 0) {
        PruneForbidden((uint16_t *)ADDR(Deck_Opponent), &Net_DeckCount);
        PruneForbidden((uint16_t *)ADDR(Net_DeckBuffer), &Deck_OpponentCount);
    }
    return 0;
}

/* Clears the write buffer, reads my or the opponent's deck into it, then saves it to the file. */
GAME_FN(0x44a830, THISCALL, uint32_t, DeckStore_SaveDeck,
        (DeckStore *self, uint32_t mode, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length,
         uint32_t name_room)) {
    Buffer *buffer = &self->buffer;
    uint32_t name[4];
    uint32_t status;

    CALL(ByteBuffer_BeginWrite, buffer);
    FIELD(uint8_t, self, 0x28) = 1;
    FIELD(uint32_t, self, 0x2c) = 0;
    buffer->length = (uint32_t)buffer->data;

    if (mode == 0) {
        CALL(DeckStore_ReadMyDeck, self, 0);
    } else if (mode == 1) {
        CALL(DeckStore_ReadOpponentDeck, self);
    }

    name[0] = (uint32_t)(uint8_t)name_alloc;
    name[1] = 0;
    name[2] = 0;
    name[3] = 0;
    CALL(String_AssignSub, name, STACK_ARGS(uint32_t, 1), 0, String_NoPosition);

    status = CALL(ByteBuffer_SaveFile, buffer, name[0], name[1], name[2], name[3]);
    CALL(ByteBuffer_BeginWrite, buffer);

    if (name_text != 0) {
        uint8_t *block = name_text - 1;
        uint8_t users = block[0];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, block);
        } else {
            block[0] = users - 1;
        }
    }
    return status;
}

/* Loads the deck file into the write buffer, then reads my or the opponent's deck out of it. */
GAME_FN(0x44a920, THISCALL, uint32_t, DeckStore_LoadDeck,
        (DeckStore *self, int32_t mode, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length,
         uint32_t name_room, uint32_t skip)) {
    uint32_t path[4];
    uint32_t status;

    path[0] = 0;
    *(uint8_t *)&path[0] = (uint8_t)name_alloc;
    path[1] = 0;
    path[2] = 0;
    path[3] = 0;
    CALL(String_AssignSub, path, STACK_ARGS(uint32_t, 1), 0, String_NoPosition);
    status = CALL(ByteBuffer_LoadFile, &self->buffer, path[0], path[1], path[2], path[3]);
    self->unknown_88 = status;

    if (status == 0) {
        FIELD(uint8_t, self, 0x28) = 0;
        FIELD(uint32_t, self, 0x2c) = 0;
        if (mode == 0) {
            status = CALL(DeckStore_ReadMyDeck, self, skip);
            self->unknown_88 = status;
        } else if (mode == 1) {
            status = CALL(DeckStore_ReadOpponentDeck, self);
            self->unknown_88 = status;
        }
    }

    CALL(ByteBuffer_BeginWrite, &self->buffer);
    status = self->unknown_88;
    Text_Release(name_text);
    return status;
}

/* Lets go of a string's text, written out so the free and the decrement keep their original shape. */
static void ReleaseText(uint8_t *text) {
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(text - 1));
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
}

/* Loads and checks my deck, makes a starter deck if it can't be read. */
GAME_FN(0x44aa00, THISCALL, uint32_t, DeckStore_LoadMyDeck,
        (DeckStore *self, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length, uint32_t name_room)) {
    uint32_t name[4];
    uint32_t copy[4];
    uint32_t file_name[4];
    int failed = 0;

    name[0] = name_alloc;
    name[1] = (uint32_t)name_text;
    name[2] = name_length;
    name[3] = name_room;

    CALL(String_CopyConstruct, copy, name);
    uint32_t status = CALL(DeckStore_LoadDeck, self, 0, copy[0], copy[1], copy[2], copy[3], 0);

    if (status == 0) {
        uint16_t main_count = Deck_MainCount;
        if (main_count > 80 || main_count < 40 || Deck_SideCount > 15 || Deck_FusionCount > 15)
            failed = 1;
    } else if (status == 0xb) {
        failed = 1;
    } else {
        CALL(Deck_MakeStarter);
        CALL(Deck_RemoveForbidden);
        file_name[0] = name[0] & 0xff;
        file_name[1] = 0;
        file_name[2] = 0;
        file_name[3] = 0;
        CALL(String_AssignSub, file_name, name, 0, String_NoPosition);
        CALL(DeckStore_SaveDeck, self, 0, file_name[0], file_name[1], file_name[2], file_name[3]);
    }

    ReleaseText((uint8_t *)name[1]);
    return failed ? 0xb : 0;
}

/* Takes the deck that sits behind the trunk in the trunk file. */
GAME_FN(0x44ab40, THISCALL, uint32_t, DeckStore_LoadTrunkDeck, (DeckStore *self, String *source)) {
    /* an empty std::string that copies the source's allocator byte, handed to ByteBuffer_LoadFile by value */
    volatile uint32_t path[4];
    path[0] = (ORIG_STACK(uint32_t, 0x0) & 0xffffff00u) | (uint32_t)source->alloc;
    path[1] = 0;
    path[2] = 0;
    path[3] = 0;

    CALL(String_AssignSub, path, source, 0, String_NoPosition);

    self->unknown_88 = CALL(ByteBuffer_LoadFile, &self->buffer, path[0], path[1], path[2], path[3]);

    if (self->unknown_88 == 0) {
        uint8_t *start = self->buffer.data;
        /* size of the loaded data, as the difference of the two buffer positions */
        int32_t size = start ? (int32_t)(self->buffer.length - (uint32_t)start) : 0;

        FIELD(uint8_t, self, 0x28) = 0;
        FIELD(uint32_t, self, 0x2c) = 0;

        if (size > 0x13c6) {
            uint32_t count = 0x13c6;
            do {
                CALL(ByteBuffer_TransferByte, &self->buffer, &source);
                count--;
            } while (count != 0);
            self->unknown_88 = CALL(DeckStore_ReadMyDeck, self, 1);
            CALL(ByteBuffer_BeginWrite, &self->buffer);
            return self->unknown_88;
        }
        Deck_MainCount = 0;
        Deck_FusionCount = 0;
        Deck_SideCount = 0;
    }

    CALL(ByteBuffer_BeginWrite, &self->buffer);
    return self->unknown_88;
}

/* Builds "<source>/trunk.ydt" into a local path string, opens it, and on failure stores the source into self->name. */
GAME_FN(0x44ac10, THISCALL, int32_t, DeckStore_OpenTrunk, (DeckStore *self, String *source)) {
    String path;
    const char *suffix = (const char *)STR(0x5ebb3c, "/trunk.ydt"); /* "/trunk.ydt" */

    path.alloc = source->alloc;
    String_Reset(&path);

    CALL(String_AssignSub, &path, source, 0, String_NoPosition);

    uint32_t suffix_len = 0;
    while (suffix[suffix_len] != '\0') suffix_len++;

    if (String_NoPosition - path.length <= suffix_len)
        CALL(String_ThrowLengthError);

    if (suffix_len != 0) {
        uint32_t new_length = path.length + suffix_len;
        if ((uint8_t)CALL(String_Reserve, &path, new_length, 0) != 0) {
            char *dst = path.text + path.length;
            for (uint32_t i = 0; i < suffix_len; i++)
                dst[i] = suffix[i];
            CALL(String_SetLength, &path, new_length);
        }
    }

    int32_t handle = (int32_t)CALL(SaveFile_LoadFrom, SaveFile_Instance, &path);
    if (handle == 0) {
        CALL(String_AssignSub, &self->name, source, 0, String_NoPosition);
        CALL_FAST(AT_DeckStore_LoadTrunkDeck, DeckStore_Instance, 0, &path);
    }

    if (path.text != NULL) {
        uint8_t *users = (uint8_t *)path.text - 1;
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }

    return handle;
}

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

/* Empties the buffer, writes everything into it and saves it to the file named by the
 * by-value string name0..name3. */
GAME_FN(0x44aff0, THISCALL, uint32_t, DeckStore_SaveReplay,
        (DeckStore *self, uint32_t name0, uint32_t name1, uint32_t name2, uint32_t name3)) {
    String *path = STACK_ARGS(String, 0);
    Buffer *buffer = &self->buffer;
    uint32_t name[4] = { 0 };       /* room for the file name as a by-value string */

    CALL(ByteBuffer_BeginWrite, buffer);
    self->unknown_28[0] = 1;                        /* write through the decoding vector */
    FIELD(uint32_t, self, 0x2c) = 0;                /* the stream position back to the start */
    FIELD(uint32_t, buffer, 0xc) = FIELD(uint32_t, buffer, 8);  /* the byte vector starts empty */

    if (CALL(DeckStore_XferReplay, self, 0) != 0) {
        Text_Release(path->text);
        return 1;
    }

    *(uint8_t *)name = path->alloc;
    CALL(String_AssignSub, name, path, 0, String_NoPosition);
    uint32_t failed = CALL(ByteBuffer_SaveFile, buffer, name[0], name[1], name[2], name[3]);
    CALL(ByteBuffer_BeginWrite, buffer);
    Text_Release(path->text);
    return failed;
}

/* copies a substring of a by-value string argument into a temporary string, forwards it, then releases the argument's refcounted buffer */
GAME_FN(0x44b100, THISCALL, uint32_t, DeckStore_LoadReplay,
        (DeckStore *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5))
{
    String *replay_name = STACK_ARGS(String, 0);   /* the by-value std::string argument */
    uint32_t temp[4];
    uint32_t result;

    /* the temporary string handed on, itself by value: only its allocator byte is set, the padding stays unset */
    *(uint8_t *)temp = (uint8_t)arg1;
    temp[1] = 0;
    temp[2] = 0;
    temp[3] = 0;
    CALL(String_AssignSub, temp, replay_name, 0, String_NoPosition);

    result = CALL(ByteBuffer_LoadFile, &self->buffer, temp[0], temp[1], temp[2], temp[3]);
    if (result == 0) {
        self->unknown_28[0] = 0;
        FIELD(uint32_t, self, 0x2c) = 0;
        result = CALL(DeckStore_XferReplay, self, arg5);
        if (result == 0) {
            uint32_t first_entry = (uint32_t)(uintptr_t)self->entries.first;
            self->unknown_8c = 1;
            FIELD(uint32_t, self, 0x30) = first_entry;
        }
    }

    CALL(ByteBuffer_BeginWrite, &self->buffer);

    uint32_t text = (uint32_t)(uintptr_t)replay_name->text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }

    return result;
}

/* Reads two bytes into buf: either copies them from the vector's data (advancing the index at this+0x18),
   or inserts them into the sub-vector at this+0x04 when the flag at this+0x14 is set */
GAME_FN(0x44b580, THISCALL, uint32_t, Stream_XferU16, (uint8_t *self, uint8_t *buf)) {
    Vector *vec = (Vector *)(self + 4);
    if (FIELD(uint8_t, self, 0x14) != 0) {
        for (int i = 0; i < 2; i++) {
            CALL(Vector_InsertBytes, vec, vec->last, 1, buf + i);
        }
    } else {
        for (int i = 0; i < 2; i++) {
            uint32_t idx = FIELD(uint32_t, self, 0x18);
            FIELD(uint32_t, self, 0x18) = idx + 1;
            buf[i] = vec->first[idx];
        }
    }
    return (uint32_t)(uintptr_t)self;
}

/* Reads four bytes into dst: either from the vector's data (advancing the index at this+0x18),
   or, when the flag at this+0x14 is set, by inserting four single bytes into the sub-vector at this+0x04 */
GAME_FN(0x44b5e0, THISCALL, uint8_t *, Stream_XferU32, (uint8_t *self, uint8_t *dst)) {
    Vector *vec = (Vector *)(self + 4);
    if (FIELD(uint8_t, self, 0x14) != 0) {
        for (int i = 0; i < 4; i++) {
            CALL(Vector_InsertBytes, vec, vec->last, 1, dst + i);
        }
        return self;
    }
    for (int i = 0; i < 4; i++) {
        uint32_t idx = FIELD(uint32_t, self, 0x18);
        FIELD(uint32_t, self, 0x18) = idx + 1;
        dst[i] = vec->first[idx];
    }
    return self;
}

GAME_EMPTY_INIT(0x44b8b0, Lan_StaticInitNames)

GAME_FN(0x44b8e0, CDECLCALL, uint32_t, Lan_InitNames, (void)) {
    CALL(Lan_ConstructNames);
    return CALL(Lan_RegisterNamesDtor);
}

/* constructs the two strings that hold both players' names */
GAME_FN(0x44b8f0, CDECLCALL, uint32_t, Lan_ConstructNames, (void)) {
    return CALL(Array_ConstructEach, ADDR(Lan_MyName), 0x10, 2, AT_Vector_ConstructElement, AT_RefString_Tidy);
}

/* registers Lan_DestroyNames to run when the program ends */
GAME_FN(0x44b910, CDECLCALL, uint32_t, Lan_RegisterNamesDtor, (void)) {
    return CALL(Exit_Register, AT_Lan_DestroyNames);
}

/* lazy one-time initialization of a 16-entry vector of objects destroyed by RefString_Tidy */
GAME_FN(0x44b920, CDECLCALL, void, Lan_DestroyNames, (void)) {
    uint8_t flags = Lan_NamesInit;
    if (!(flags & 1)) {
        Lan_NamesInit = flags | 1;
        CALL(Array_DestructEach, ADDR(Lan_MyName), 0x10, 2, AT_RefString_Tidy);
    }
}
