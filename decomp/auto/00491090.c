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
