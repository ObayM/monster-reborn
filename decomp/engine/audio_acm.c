/* Compressed audio through ACM */
#include "../types/audio_reader.h"

/* asks the source file to release itself, through entry 8 of its vtable */
static uint32_t Source_Release(void *source)
{
    uint32_t release = FIELD(uint32_t, FIELD(uint32_t, source, 0), 0x08);
    return CALL_THIS(release, source, 1) & 0xFFFFFF00u;
}

/* opens the file and prepares an ACM stream that converts it to PCM */
GAME_FN(0x491090, THISCALL, uint32_t, AcmReader_Open, (uint8_t *self, uint32_t path)) {
    AcmReader *reader = (AcmReader *)(self - 0x40);  /* this is the virtual base at the end of the reader */
    WavFile *source = (WavFile *)CALL(WavFile_OpenAny, path);

    if (source == NULL)
        return 0;

    uint32_t get_format = FIELD(uint32_t, FIELD(uint32_t, source, 0), 0x1c);
    WaveFormat *source_format = (WaveFormat *)CALL_THIS(get_format, source);
    reader->source_format = source_format;

    if (source_format == NULL || source_format->tag == 1)
        return Source_Release(source);

    /* what we convert to: a zeroed 18-byte PCM format */
    FIELD(uint32_t, &reader->format, 0x00) = 0;
    FIELD(uint32_t, &reader->format, 0x04) = 0;
    FIELD(uint32_t, &reader->format, 0x08) = 0;
    FIELD(uint32_t, &reader->format, 0x0c) = 0;
    reader->format.extra_size = 0;
    reader->format.tag = 1;

    /* acmFormatSuggest: fill in the details for the source's format tag */
    if (CALL_STD(0x5cff0c, 0, (uint32_t)reader->source_format, (uint32_t)&reader->format, 0x12, 0x10000) != 0)
        return Source_Release(source);

    /* acmStreamOpen */
    if (CALL_STD(0x5cff06, (uint32_t)&reader->acm_stream, 0, (uint32_t)reader->source_format,
                 (uint32_t)&reader->format, 0, 0, 0, 0x04) != 0)
        return Source_Release(source);

    /* acmStreamSize: how many output bytes one source block converts to */
    uint16_t block_align = reader->source_format->block_align;
    uint32_t out_size = path;
    uint32_t acm_stream = reader->acm_stream;
    uint32_t result = CALL_STD(0x5cff00, acm_stream, block_align, (uint32_t)&out_size, 0);

    uint32_t input_size = (result == 0) ? out_size : 0;
    reader->input_size = input_size;
    reader->source = (uint32_t)source;
    return (input_size & 0xFFFFFF00u) | 1u;
}

/* the two buffer pointers, moved around as plain words */
#define WORD_OF(member) (*(volatile uint32_t *)&(member))

/* the compiler's rep movs: whole dwords first, then the bytes left over */
static void copy_forward(uint32_t to, uint32_t from, uint32_t count) {
    for (uint32_t n = count >> 2; n != 0;) {
        n--;
        uint32_t word = *(volatile uint32_t *)from;
        *(volatile uint32_t *)to = word;
        from += 4;
        to += 4;
    }
    for (uint32_t n = count & 3; n != 0;) {
        n--;
        *(volatile uint8_t *)to = *(volatile uint8_t *)from;
        from++;
        to++;
    }
}

static uint32_t read_word(uint32_t address) {
    return *(volatile uint32_t *)address;
}

/* reader->looping, read as the single byte it is */
static uint8_t is_looping(volatile AcmReader *reader) {
    return *(volatile uint8_t *)((uint32_t)reader + offsetof(AcmReader, looping));
}

/* the method in an object's vtable slot */
static uint32_t method(uint32_t object, uint32_t slot) {
    uint32_t vtable = read_word(object);
    return read_word(vtable + slot);
}

/* copies count converted bytes out and forgets the buffer once it's used up */
static void take_output(volatile AcmReader *reader, uint32_t dest, uint32_t count) {
    uint32_t from = WORD_OF(reader->output);
    from += reader->output_position;
    copy_forward(dest, from, count);
    uint32_t left = reader->output_left;
    uint32_t position = reader->output_position;
    left -= count;
    position += count;
    reader->output_left = left;
    reader->output_position = position;
    if (left == 0)
        reader->output_position = 0;
}

/* allocates a block, or grows the one there is */
static uint32_t global_fit(uint32_t block, uint32_t size) {
    uint32_t got;
    if (block == 0)
        got = WIN32(GlobalAlloc, 0, size);
    else if (WIN32(GlobalSize, block) < size)
        got = WIN32(GlobalReAlloc, block, size, 2);
    else
        got = block;
    if (got == 0)
        WIN32(GetLastError);
    return got;
}

/* Reads converted sound into dest: what's left over from last time first, then more from the source.
 * self is the reader's virtual base at 0x40. */
GAME_FN(0x491220, THISCALL, uint32_t, AcmReader_Read, (uint8_t *self, uint8_t *dest, uint32_t size)) {
    volatile AcmReader *reader = (volatile AcmReader *)(self - 0x40);
    uint32_t to = (uint32_t)dest;
    volatile uint32_t sizes[2];    /* what acmStreamSize asks for, and what the source gave */

    if (to == 0)
        return 0;

    uint32_t take = reader->output_left;
    if (take >= size)
        take = size;
    if (take != 0) {
        uint32_t out = to;
        to += take;
        size -= take;
        take_output(reader, out, take);
    }
    if (size == 0)
        return take;

    uint32_t block = reader->input_size;
    if (block > size) {
        uint32_t stream = reader->acm_stream;
        if (CALL_STD(0x5cff00, stream, block, &sizes[0], 1) != 0)    /* acmStreamSize */
            return 0;

        uint32_t output = WORD_OF(reader->output);
        uint32_t wanted = reader->input_size;
        uint32_t got;
        if (output == 0)
            got = WIN32(GlobalAlloc, 0, wanted);
        else if (WIN32(GlobalSize, WORD_OF(reader->input)) < wanted)    /* asks about the other buffer */
            got = WIN32(GlobalReAlloc, output, wanted, 2);
        else
            got = output;
        if (got == 0)
            WIN32(GetLastError);

        uint32_t input_size = sizes[0];
        WORD_OF(reader->output) = got;
        uint32_t input = global_fit(WORD_OF(reader->input), input_size);
        WORD_OF(reader->input) = input;

        uint32_t source = reader->source;
        uint32_t read = CALL_THIS(method(source, 0xc), source, input, input_size);
        if (read != sizes[0] && is_looping(reader)) {
            source = reader->source;
            CALL_THIS(method(source, 0x10), source);
        }

        uint32_t room = reader->input_size;
        uint32_t out = WORD_OF(reader->output);
        uint32_t in = WORD_OF(reader->input);
        uint32_t converted = CALL(AcmReader_Convert, reader, in, read, out, room);
        reader->output_left = converted;
        reader->output_position = 0;

        uint32_t rest = converted;
        if (rest >= size)
            rest = size;
        if (rest == 0)
            return 0;
        take_output(reader, to, rest);
        return rest;
    } else {
        uint32_t stream = reader->acm_stream;
        if (CALL_STD(0x5cff00, stream, size, &sizes[0], 1) != 0)
            return 0;

        uint32_t input = global_fit(WORD_OF(reader->input), sizes[0]);
        WORD_OF(reader->input) = input;

        uint32_t source = reader->source;
        uint32_t read = CALL_THIS(method(source, 0xc), source, input, sizes[0]);
        uint32_t in = WORD_OF(reader->input);
        sizes[1] = read;
        uint32_t converted = CALL(AcmReader_Convert, reader, in, read, to, size);

        if (sizes[1] != sizes[0] && is_looping(reader)) {
            /* the source ran out: rewind it and fill the rest */
            source = reader->source;
            CALL_THIS(method(source, 0x10), source);
            uint32_t vbtable = reader->vbtable;
            uint32_t base = read_word(vbtable + 4) + (uint32_t)reader;
            return converted + CALL_THIS(method(base, READER_READ), base, to + converted, size - converted);
        }
        return converted;
    }
}

typedef struct {
    uint32_t cbStruct;        /* 0x00 */
    uint32_t fdwStatus;       /* 0x04 */
    uint32_t dwUser;          /* 0x08 */
    uint32_t pbSrc;           /* 0x0c */
    uint32_t cbSrcLength;     /* 0x10 */
    uint32_t cbSrcLengthUsed; /* 0x14 */
    uint32_t dwSrcUser;       /* 0x18 */
    uint32_t pbDst;           /* 0x1c */
    uint32_t cbDstLength;     /* 0x20 */
    uint32_t cbDstLengthUsed; /* 0x24 */
    uint32_t dwDstUser;       /* 0x28 */
    uint32_t dwReserved[10];  /* 0x2c */
} AcmStreamHeader;
_Static_assert(sizeof(AcmStreamHeader) == 0x54, "AcmStreamHeader size");
_Static_assert(offsetof(AcmStreamHeader, cbStruct) == 0x00, "cbStruct");
_Static_assert(offsetof(AcmStreamHeader, pbSrc) == 0x0c, "pbSrc");
_Static_assert(offsetof(AcmStreamHeader, cbSrcLength) == 0x10, "cbSrcLength");
_Static_assert(offsetof(AcmStreamHeader, cbSrcLengthUsed) == 0x14, "cbSrcLengthUsed");
_Static_assert(offsetof(AcmStreamHeader, pbDst) == 0x1c, "pbDst");
_Static_assert(offsetof(AcmStreamHeader, cbDstLength) == 0x20, "cbDstLength");
_Static_assert(offsetof(AcmStreamHeader, cbDstLengthUsed) == 0x24, "cbDstLengthUsed");

/* Runs the ACM conversion and fills silent audio when no destination bytes came out. */
GAME_FN(0x4914b0, THISCALL, uint32_t, AcmReader_Convert,
        (AcmReader *self, uint32_t source_data, uint32_t source_size, uint32_t dest_data, uint32_t dest_size))
{
    AcmStreamHeader header;
    uint32_t *word = (uint32_t *)&header;
    uint32_t i;

    for (i = 0; i < 0x15; i++) {
        word[i] = 0;
    }
    header.cbStruct = 0x54;
    header.pbSrc = source_data;
    header.cbSrcLength = source_size;
    header.pbDst = dest_data;
    header.cbDstLength = dest_size;

    if (CALL_STD(0x5cff1e, self->acm_stream, &header, 0) != 0) {
        WIN32(GetLastError);
        return 0;
    }
    if (CALL_STD(0x5cff18, self->acm_stream, &header, 4) != 0) {
        WIN32(GetLastError);
        return 0;
    }
    if (CALL_STD(0x5cff12, self->acm_stream, &header, 0) != 0) {
        WIN32(GetLastError);
        return 0;
    }

    uint32_t consumed = header.cbSrcLengthUsed - source_size;
    uint32_t *source = (uint32_t *)self->source;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, source, 0), 0x14), source, consumed);

    if (header.cbDstLengthUsed != 0) {
        return header.cbDstLengthUsed;
    }

    uint32_t silence = (self->format.bits == 8) ? 0x80 : 0;
    uint32_t fill = silence;
    fill |= fill << 8;
    fill |= fill << 16;

    uint32_t *out32 = (uint32_t *)dest_data;
    for (i = dest_size >> 2; i != 0; i--) {
        *out32++ = fill;
    }
    uint8_t *out8 = (uint8_t *)out32;
    for (i = dest_size & 3; i != 0; i--) {
        *out8++ = (uint8_t)silence;
    }
    return dest_size;
}

/* Builds an AcmReader: the base subobject sits at the end, where its vbtable says. */
GAME_FN(0x4915c0, CDECLCALL, uint32_t, AcmReader_Create, (void)) {
    AcmReader *reader = (AcmReader *)CALL(Mem_Alloc, sizeof(AcmReader));
    if (reader == NULL) {
        return 0;
    }
    reader->vbtable = ADDR(AcmReader_Vbtable);
    reader->base_vtbl = ADDR(AudioReader_BaseVtable);

    uint32_t *vbtable = (uint32_t *)reader->vbtable;
    uint32_t base_offset = vbtable[1];
    *(uint32_t *)((uint8_t *)reader + base_offset) = ADDR(AcmReader_Vtable);
    vbtable = (uint32_t *)reader->vbtable;
    base_offset = vbtable[1];
    *(uint32_t *)((uint8_t *)reader + base_offset - 4) = base_offset - 0x40;

    reader->source_format = NULL;
    /* the WaveFormat at 0x08, zeroed with the constructor's own widths */
    *(uint32_t *)((uint8_t *)reader + 0x08) = 0;
    *(uint32_t *)((uint8_t *)reader + 0x0c) = 0;
    *(uint32_t *)((uint8_t *)reader + 0x10) = 0;
    *(uint32_t *)((uint8_t *)reader + 0x14) = 0;
    *(uint16_t *)((uint8_t *)reader + 0x18) = 0;
    reader->acm_stream = 0;
    reader->output = NULL;
    reader->output_left = 0;
    reader->output_position = 0;
    reader->input_size = 0;
    reader->input = NULL;
    reader->source = 0;
    reader->looping = 1;

    vbtable = (uint32_t *)reader->vbtable;
    base_offset = vbtable[1];
    return (uint32_t)((uint8_t *)reader + base_offset);
}

/* Lets go of a reader through its virtual destructor. */
GAME_FN(0x491640, THISCALL, void, AudioReader_Release, (void *self))
{
    if (self) VCALL(self, READER_DELETE, 1);
}

/* Scalar deleting destructor of the reader base: frees the object when the delete flag is set. */
GAME_FN(0x491650, THISCALL, void *, AudioReader_DeleteBase, (void *self, uint8_t flags)) {
    *(uint32_t *)self = ADDR(AudioReader_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* releases the reader this pointer owns, if the pointer is enabled and set */
GAME_FN(0x491670, THISCALL, void, AudioReaderPtr_Destruct, (uint8_t *self)) {
    if (self[0] != 0) {
        uint32_t reader = FIELD(uint32_t, self, 4);
        if (reader != 0) {
            uint32_t vtable = *(uint32_t *)reader;
            CALL_THIS(*(uint32_t *)(vtable + 8), reader, 1);
        }
    }
}

GAME_EMPTY_INIT(0x491690, AcmReader_StaticInit)

/* scalar deleting destructor: restores the vtables, closes the source and the ACM stream, frees the buffers */
GAME_FN(0x4916c0, THISCALL, uint32_t, AcmReader_Delete, (uint32_t self, uint32_t flags)) {
    AcmReader *reader = (AcmReader *)((uint8_t *)self - *(uint32_t *)(self - 4u) - 0x40u);

    uint32_t *vbtable = (uint32_t *)reader->vbtable;
    *(uint32_t *)((uint8_t *)reader + vbtable[1]) = ADDR(AcmReader_Vtable);

    vbtable = (uint32_t *)reader->vbtable;
    uint32_t offset = vbtable[1];
    *(uint32_t *)((uint8_t *)reader + offset - 4) = offset - 0x40;

    if (reader->source != 0) {
        uint32_t source = reader->source;
        uint32_t vtable = *(uint32_t *)source;
        CALL_THIS(*(uint32_t *)(vtable + 8), source, 1);
    }

    uint32_t stream = reader->acm_stream;
    if (stream != 0) {
        CALL_STD(0x5cff24, stream, 0);
    }

    uint32_t global_free = IMPORT(GlobalFree);
    if (reader->input != 0) {
        CALL_STD(global_free, reader->input);
    }
    if (reader->output != 0) {
        CALL_STD(global_free, reader->output);
    }

    reader->base_vtbl = ADDR(AudioReader_BaseVtable);

    if (flags & 1) {
        CALL(Mem_Free, reader);
    }
    return (uint32_t)reader;
}

/* adjustor thunk: backs this up by the displacement stored at [this-4], then tail-calls the real method */
GAME_FN(0x491750, THISCALL, uint32_t, AcmReader_OpenThunk, (uint8_t *self, uint32_t arg)) {
    return CALL(AcmReader_Open, self - *(uint32_t *)(self - 4), arg);
}

/* adjustor thunk: backs this up by the displacement stored at [this-4], then tail-calls the real method */
GAME_FN(0x491760, THISCALL, uint32_t, AcmReader_ReadThunk, (uint8_t *self, uint8_t *dest, uint32_t size)) {
    return CALL(AcmReader_Read, self - *(uint32_t *)(self - 4), dest, size);
}

/* adjustor thunk: backs this up by the displacement stored at [this-4], then jumps to the real method */
GAME_FN(0x491770, THISCALL, uint32_t, AcmReader_GetDurationMsThunk, (uint8_t *self)) {
    uint32_t owner = (uint32_t)(self - *(uint32_t *)(self - 4));
    guest_shift(4);   /* a jmp */
    return CALL(AcmReader_GetDurationMs, owner);
}

/* duration in milliseconds: the stream's size times 1000, divided by the output format's bytes per second */
GAME_FN(0x491780, THISCALL, uint32_t, AcmReader_GetDurationMs, (uint8_t *self)) {
    uint32_t vbtable = FIELD(uint32_t, self, -0x40);
    uint32_t offset = FIELD(uint32_t, vbtable, 0x04);
    uint32_t obj = offset + (uint32_t)(uintptr_t)self - 0x40;
    uint32_t size = VCALL(obj, READER_GET_SIZE);

    uint32_t low = CALL(Crt_Multiply64, size, 0, 1000, 0);
    uint32_t low_part = (size & 0xffff) * 1000;
    uint32_t high_part = (size >> 16) * 1000;
    uint32_t high = ((low_part >> 16) + high_part) >> 16;

    uint32_t bytes_per_second = FIELD(uint32_t, self, -0x30);
    return CALL(Crt_DivideU64, low, high, bytes_per_second, 0);
}

/* adjustor thunk: backs this up by the displacement stored at [this-4], then jumps to the real method */
GAME_FN(0x4917c0, THISCALL, uint32_t, AcmReader_GetPositionMsThunk, (uint32_t self)) {
    uint32_t owner = self - *(uint32_t *)(self - 4);
    guest_shift(4);   /* a jmp */
    return CALL(AcmReader_GetPositionMs, owner);
}

/* Converts the source's position to milliseconds. */
GAME_FN(0x4917d0, THISCALL, uint32_t, AcmReader_GetPositionMs, (uint8_t *self)) {
    AcmReader *reader = (AcmReader *)(self - 0x40);
    WavFile *source = (WavFile *)reader->source;
    uint32_t position = VCALL(source, 0x18);
    uint32_t bytes_per_second = reader->source_format->bytes_per_second;

    uint32_t low = CALL(Crt_Multiply64, position, 0, 1000, 0);
    uint32_t high = (uint32_t)(((uint64_t)position * 1000) >> 32);
    return CALL(Crt_DivideU64, low, high, bytes_per_second, 0);
}

/* Adjusts this by the vtordisp at [this-4], then jumps to AcmReader_Seek. */
GAME_FN(0x491800, THISCALL, uint32_t, AcmReader_SeekThunk, (uint8_t *self, uint32_t size)) {
    guest_shift(8);   /* a jmp */
    return CALL(AcmReader_Seek, self - FIELD(uint32_t, self, -4), size);
}

/* Asks the codec how much input it needs and makes the source ready for it. */
GAME_FN(0x491810, THISCALL, uint8_t, AcmReader_Seek, (uint8_t *self, uint32_t size)) {
    AcmReader *reader = (AcmReader *)(self - 0x40);
    uint32_t bytes = size;
    if (CALL_STD(0x5cff00, reader->acm_stream, size, &bytes, 1)) bytes = 0;

    WavFile *source = (WavFile *)reader->source;
    VCALL(source, 0x10);
    source = (WavFile *)reader->source;
    VCALL(source, 0x14, bytes);
    return 1;
}
