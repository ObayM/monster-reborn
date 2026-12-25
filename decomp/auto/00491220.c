#include "../types/audio_reader.h"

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
