/* Where music comes from: plain PCM wav, compressed wav through ACM, DirectShow, or a plug-in DLL.
 * The readers have a virtual base at the end, so their methods get its address as this */
#pragma once
#include "std.h"

enum {
    READER_DELETE = 0x00,
    READER_RELEASE = 0x04,
    READER_OPEN = 0x08,
    READER_READ = 0x0c,
    READER_GET_DURATION_MS = 0x10,
    READER_GET_POSITION_MS = 0x14,
    READER_SEEK = 0x18,
    READER_SET_LOOPING = 0x1c,
    READER_GET_WAVE_FORMAT = 0x20,
    READER_GET_SIZE = 0x24,
    READER_SECONDS_TO_BYTES = 0x28,
    READER_MS_TO_BYTES = 0x2c,
    READER_BYTES_TO_MS = 0x30,
};

/* Windows' WAVEFORMATEX, 0x12 bytes there, padded here */
typedef struct WaveFormat {
    uint16_t tag;               /* 0x00  1 is PCM */
    uint16_t channels;          /* 0x02 */
    uint32_t samples_per_second;/* 0x04 */
    uint32_t bytes_per_second;  /* 0x08 */
    uint16_t block_align;       /* 0x0c */
    uint16_t bits;              /* 0x0e */
    uint16_t extra_size;        /* 0x10 */
} WaveFormat;
_Static_assert(sizeof(WaveFormat) == 0x14, "WaveFormat");

/* the chunks of a RIFF file (vtable WavFile_Vtable, base WavFile_BaseVtable at 0x54) */
typedef struct WavFile {
    uint32_t vbtable;           /* 0x00 */
    String name;                /* 0x04 */
    uint32_t data_size;         /* 0x14 */
    WaveFormat *format;         /* 0x18 */
    uint32_t data_start;        /* 0x1c */
    uint8_t file[0x34];         /* 0x20 */
    uint32_t base_vtbl;         /* 0x54 */
} WavFile;
_Static_assert(sizeof(WavFile) == 0x58, "WavFile");
_Static_assert(offsetof(WavFile, format) == 0x18, "WavFile.format");

typedef struct PcmReader {      /* vtable PcmReader_Vtable */
    uint32_t vtbl;              /* 0x00 */
    uint32_t vbtable;           /* 0x04 */
    WaveFormat *format;         /* 0x08 */
    uint32_t source;            /* 0x0c  WavFile */
    uint8_t looping;            /* 0x10 */
    uint32_t unknown_14;        /* 0x14 */
    uint32_t base_vtbl;         /* 0x18 */
} PcmReader;
_Static_assert(sizeof(PcmReader) == 0x1c, "PcmReader");

typedef struct AcmReader {      /* vtable AcmReader_Vtable */
    uint32_t vbtable;           /* 0x00 */
    WaveFormat *source_format;  /* 0x04 */
    WaveFormat format;          /* 0x08  what it converts to */
    uint32_t acm_stream;        /* 0x1c */
    uint8_t *output;            /* 0x20 */
    uint32_t output_left;       /* 0x24 */
    uint32_t output_position;   /* 0x28 */
    uint32_t input_size;        /* 0x2c */
    uint8_t *input;             /* 0x30 */
    uint32_t source;            /* 0x34  WavFile */
    uint8_t looping;            /* 0x38 */
    uint32_t unknown_3c;        /* 0x3c */
    uint32_t base_vtbl;         /* 0x40 */
} AcmReader;
_Static_assert(sizeof(AcmReader) == 0x44, "AcmReader");
_Static_assert(offsetof(AcmReader, source) == 0x34, "AcmReader.source");

typedef struct DShowReader {
    uint32_t vbtable;           /* 0x00 */
    WaveFormat format;          /* 0x04 */
    uint32_t multimedia_stream; /* 0x18  IAMMultiMediaStream */
    uint32_t stream_1c;         /* 0x1c */
    uint32_t media_stream;      /* 0x20 */
    uint32_t com_24;            /* 0x24 */
    uint32_t audio_stream;      /* 0x28 */
    uint32_t audio_data;        /* 0x2c */
    uint32_t sample;            /* 0x30 */
    uint8_t looping;            /* 0x34 */
    uint32_t unknown_38;        /* 0x38 */
    uint32_t base_vtbl;         /* 0x3c */
} DShowReader;
_Static_assert(sizeof(DShowReader) == 0x40, "DShowReader");

/* a plug-in DLL (vtable Module_Vtable) */
typedef struct Module {
    uint32_t vtbl;              /* 0x00 */
    uint32_t handle;            /* 0x04 */
    String path;                /* 0x08 */
} Module;
_Static_assert(sizeof(Module) == 0x18, "Module");

enum {                          /* AudioReaderFactory, vtable AudioReaderFactory_Vtable, only a vtable */
    READERFACTORY_DELETE = 0x00,
    READERFACTORY_OPEN = 0x04,
    READERFACTORY_ADD_PLUGIN = 0x08,
    READERFACTORY_LOAD_PLUGIN = 0x0c,
};
