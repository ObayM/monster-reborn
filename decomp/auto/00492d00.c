#include "../decomp.h"

/* Skips the ID3 tag and builds the wave format from the first frame header. */

/* the MPEGLAYER3WAVEFORMAT the object carries, at self-0x30 */
typedef struct Mp3WaveFormat {
    uint16_t formatTag;       /* 0x00 */
    uint16_t channels;        /* 0x02 */
    uint32_t sampleRate;      /* 0x04 */
    uint32_t avgBytesPerSec;  /* 0x08 */
    uint16_t blockAlign;      /* 0x0c */
    uint16_t bitsPerSample;   /* 0x0e */
    uint16_t extraSize;       /* 0x10 */
    uint16_t id;              /* 0x12 */
    uint32_t flags;           /* 0x14 */
    uint16_t blockSize;       /* 0x18 */
    uint16_t framesPerBlock;  /* 0x1a */
    uint16_t codecDelay;      /* 0x1c */
} Mp3WaveFormat;

/* the file object, self-0x38 */
typedef struct Mp3Stream {
    uint8_t opened;           /* 0x00 */
    uint8_t hasId3Tag;        /* 0x01 */
    uint8_t unused[2];
    uint32_t file;            /* 0x04  the handle from CreateFileA */
    Mp3WaveFormat format;     /* 0x08 */
    uint32_t bytesLeft;       /* 0x28  audio bytes still ahead in the file */
    uint32_t readLeft;        /* 0x2c */
    uint32_t dataOffset;      /* 0x30  where the audio data starts */
} Mp3Stream;

/* Skips the ID3 tag and builds the wave format from the first frame header. */
GAME_FN(0x492d00, THISCALL, uint32_t, Mp3File_Open, (uint8_t *self, const char *path))
{
    static const uint32_t kBitrate[7][16] = {
        {0},
        {0,0x20,0x40,0x60,0x80,0xa0,0xc0,0xe0,0x100,0x120,0x140,0x160,0x180,0x1a0,0x1c0,0},
        {0,0x20,0x30,0x38,0x40,0x50,0x60,0x70,0x80,0xa0,0xc0,0xe0,0x100,0x140,0x180,0},
        {0,0x20,0x28,0x30,0x38,0x40,0x50,0x60,0x70,0x80,0xa0,0xc0,0xe0,0x100,0x140,0},
        {0,0x20,0x30,0x38,0x40,0x50,0x60,0x70,0x80,0x90,0xa0,0xb0,0xc0,0xe0,0x100,0},
        {0,0x08,0x10,0x18,0x20,0x28,0x30,0x38,0x40,0x50,0x60,0x70,0x80,0x90,0xa0,0},
        {0,0x08,0x10,0x18,0x20,0x28,0x30,0x38,0x40,0x50,0x60,0x70,0x80,0x90,0xa0,0}
    };
    static const uint32_t kSampleRate[8] = {
        44100, 48000, 32000, 0, 22050, 24000, 16000, 0
    };

    Mp3Stream *mp3 = (Mp3Stream *)(self - 0x38);
    Mp3WaveFormat *format = &mp3->format;

    uint32_t file = WIN32(CreateFileA, path, 0x80000000u, 1u, 0u, 3u, 0x80u, 0u);
    mp3->file = file;
    if (file == 0xffffffffu) {
        return 0xffffff00u;
    }

    uint32_t fileSize = WIN32(GetFileSize, file, 0u);
    mp3->bytesLeft = fileSize;
    mp3->dataOffset = 0;
    if (mp3->bytesLeft <= 0x80u) {
        return WIN32(CloseHandle, file) & ~0xffu;
    }

    if (WIN32(ReadFile, file,
                 (uint32_t)((uint8_t *)guest_frame() + 0x14), 10u,
                 (uint32_t)((uint8_t *)guest_frame() + 0x24), 0u) == 0u) {
        return WIN32(CloseHandle, file) & ~0xffu;
    }

    /* the 10 bytes just read are the frame header, or the start of an ID3v2 tag */
    if (((uint8_t *)guest_frame())[0x14] == 0x49u) {
        if (((uint8_t *)guest_frame())[0x15] != 0x44u ||
            ((uint8_t *)guest_frame())[0x16] != 0x33u) {
            return WIN32(CloseHandle, file) & ~0xffu;
        }

        /* the tag size is stored syncsafe, and the header itself sits in front of it */
        uint32_t tagSize = ((uint8_t *)guest_frame())[0x1a];
        tagSize = (tagSize << 7) + ((uint8_t *)guest_frame())[0x1b];
        tagSize = (tagSize << 7) + ((uint8_t *)guest_frame())[0x1c];
        tagSize = (tagSize << 7) + ((uint8_t *)guest_frame())[0x1d];
        if (((uint8_t *)guest_frame())[0x17] >= 4u &&
            (((uint8_t *)guest_frame())[0x19] & 0x10u) != 0u) {
            tagSize += 0x14u;
        } else {
            tagSize += 0x0au;
        }

        if (mp3->bytesLeft <= tagSize + 0x80u) {
            return (fileSize & ~0xffu) | 1u;
        }

        WIN32(SetFilePointer, file, tagSize, 0u, 0u);
        if (WIN32(ReadFile, file,
                     (uint32_t)((uint8_t *)guest_frame() + 0x14), 4u,
                     (uint32_t)((uint8_t *)guest_frame() + 0x24), 0u) == 0u) {
            return WIN32(CloseHandle, file) & ~0xffu;
        }

        mp3->bytesLeft -= tagSize;
        mp3->dataOffset += tagSize;
    }

    if (((uint8_t *)guest_frame())[0x14] != 0xffu) {
        return WIN32(CloseHandle, file) & ~0xffu;
    }

    uint8_t frameByte1 = ((uint8_t *)guest_frame())[0x15];
    if ((frameByte1 & 0xf8u) == 0u) {
        return WIN32(CloseHandle, file) & ~0xffu;
    }

    /* 3 = layer III, 2 = layer II, 1 = layer I, 4 = reserved */
    uint32_t layer = 4u - (((uint32_t)frameByte1 >> 1) & 3u);
    if (layer == 4u) {
        return WIN32(CloseHandle, file) & ~0xffu;
    }

    uint32_t isMpeg2 = ((uint32_t)(uint8_t)(~frameByte1) >> 3) & 1u;
    uint32_t frameByte2 = ((uint8_t *)guest_frame())[0x16];

    uint32_t bitrate = kBitrate[layer + 3u * isMpeg2][frameByte2 >> 4];
    uint32_t sampleRate = kSampleRate[((frameByte2 >> 2) & 3u) + isMpeg2 * 4u];

    /* cleared a dword at a time, exactly as the original does it */
    uint32_t *cleared = (uint32_t *)format;
    cleared[0] = 0;
    cleared[1] = 0;
    cleared[2] = 0;
    cleared[3] = 0;
    cleared[4] = 0;
    cleared[5] = 0;
    cleared[6] = 0;
    format->codecDelay = 0;

    format->extraSize = 0x000c;
    format->formatTag = 0x0055;

    uint8_t frameByte3 = ((uint8_t *)guest_frame())[0x17];
    format->channels = (frameByte3 & 0xc0u) != 0xc0u ? 2u : 1u;
    format->sampleRate = sampleRate;
    format->avgBytesPerSec = (bitrate * 1000u) / 8u;
    format->blockAlign = 1;
    format->bitsPerSample = 0;
    format->id = 1;
    format->flags = 2u;

    format->blockSize = (uint16_t)((int32_t)(bitrate * 144000u) / (int32_t)sampleRate);
    format->framesPerBlock = 1;
    format->codecDelay = 0x0571;

    /* look for an ID3v1 tag in the last 128 bytes */
    WIN32(SetFilePointer, file, 0xffffff80u, 0u, 2u);
    if (WIN32(ReadFile, file,
                 (uint32_t)((uint8_t *)guest_frame() + 0x10), 3u,
                 (uint32_t)((uint8_t *)guest_frame() + 0x24), 0u) == 0u) {
        return WIN32(CloseHandle, file) & ~0xffu;
    }

    if (((uint8_t *)guest_frame())[0x10] == 0x54u &&
        ((uint8_t *)guest_frame())[0x11] == 0x41u &&
        ((uint8_t *)guest_frame())[0x12] == 0x47u) {
        mp3->hasId3Tag = 1;
        mp3->bytesLeft -= 0x80u;
    }

    mp3->bytesLeft -= 4u;
    mp3->dataOffset += 4u;
    mp3->readLeft = mp3->bytesLeft;

    uint32_t r = WIN32(SetFilePointer, file, mp3->dataOffset, 0u, 0u);
    mp3->opened = 1;
    return (r & ~0xffu) | 1u;
}
