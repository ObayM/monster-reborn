/* Reading MP3 files for music */
#include "../types/audio_reader.h"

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

/* the Mp3File object: secondary dispatch table in front, WavFile base vtable at the end */
typedef struct Mp3File_Obj {
    uint32_t *vbtable;      /* 0x00  Mp3File_Vbtable */
    uint8_t unknown_04;     /* 0x04 */
    uint8_t unknown_05;     /* 0x05 */
    uint32_t unknown_08;    /* 0x08 */
    uint8_t rest[0x30];     /* 0x0c */
    uint32_t base_vtbl;     /* 0x3c  WavFile_BaseVtable */
} Mp3File_Obj;
_Static_assert(sizeof(Mp3File_Obj) == 0x40, "Mp3File_Obj");

/* allocates a 0x40-byte object, installs its vtables and returns a pointer to its embedded subobject */
GAME_FN(0x493400, CDECLCALL, uint32_t, Mp3File_Create, (void)) {
    Mp3File_Obj *obj = (Mp3File_Obj *)CALL(Mem_Alloc, 0x40);
    if (obj == 0) {
        return 0;
    }
    obj->vbtable = (uint32_t *)ADDR(Mp3File_Vbtable);
    obj->base_vtbl = ADDR(WavFile_BaseVtable);
    uint32_t sub_offset = obj->vbtable[1];
    *(uint32_t *)((uint8_t *)obj + sub_offset) = ADDR(Mp3File_Vtable);
    sub_offset = obj->vbtable[1];
    *(uint32_t *)((uint8_t *)obj + sub_offset - 4) = sub_offset - 0x3c;
    obj->unknown_08 = 0;
    obj->unknown_05 = 0;
    obj->unknown_04 = 0;
    sub_offset = obj->vbtable[1];
    return (uint32_t)obj + sub_offset;
}

GAME_EMPTY_INIT(0x493460, Mp3File_StaticInit)

/* vtordisp this-adjustment thunk: subtracts the vtordisp value stored just before this and tail-jumps to Mp3File_Close */
GAME_FN(0x493490, THISCALL, uint32_t, Mp3File_CloseThunk, (uint32_t self)) {
    uint32_t adjusted = self - *(uint32_t *)(uintptr_t)(self - 4);
    return CALL(Mp3File_Close, adjusted);
}

/* closes the handle stored 0x38 bytes before this and clears its "open" flag */
GAME_FN(0x4934a0, THISCALL, uint32_t, Mp3File_Close, (void *self)) {
    if (FIELD(uint8_t, self, -0x38) == 0) {
        return 0;
    }
    uint32_t ok = WIN32(CloseHandle, FIELD(uint32_t, self, -0x34));
    FIELD(uint8_t, self, -0x38) = 0;
    return (ok & ~0xffu) | 1u;
}

/* adjusts this for a virtual base class before calling the real Open */
GAME_FN(0x4934c0, THISCALL, uint32_t, Mp3File_OpenThunk, (uint8_t *self, uint32_t path))
{
    guest_shift(8);   /* a jmp */
    return CALL(Mp3File_Open, self - FIELD(uint32_t, self, -4), path);
}

/* The delete of an Mp3File: walks back through the virtual-base table to the whole object,
 * restores the vtable pointers, runs the destructor and frees the memory when asked */
GAME_FN(0x4934d0, THISCALL, uint32_t, Mp3File_Delete, (uint32_t self, uint32_t flags)) {
    uint8_t *base = (uint8_t *)(uintptr_t)(self - *(uint32_t *)(self - 4) - 0x3c);

    uint32_t offset = *(uint32_t *)(*(uint32_t *)base + 4);
    *(uint32_t *)(base + offset) = ADDR(Mp3File_Vtable);

    offset = *(uint32_t *)(*(uint32_t *)base + 4);
    *(uint32_t *)(base + offset - 4) = offset - 0x3c;

    offset = *(uint32_t *)(*(uint32_t *)base + 4);
    uint8_t *reader = base + offset;
    VCALL(reader, READER_DELETE);

    *(uint32_t *)(base + 0x3c) = ADDR(WavFile_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, base);
    }
    return (uint32_t)base;
}

/* adjustor thunk: subtracts the offset stored at [this-4] and tail-calls Mp3File_Read (thiscall, ret 8) */
GAME_FN(0x493530, THISCALL, uint32_t, Mp3File_ReadThunk, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    return CALL(Mp3File_Read, self - *(uint32_t *)(self - 4), arg1, arg2);
}

/* reads up to the requested bytes, clamped to the tracked remaining count, and updates it */
GAME_FN(0x493540, THISCALL, uint32_t, Mp3File_Read, (uint8_t *self, void *buffer, uint32_t requested))
{
    uint32_t remaining = FIELD(uint32_t, self, -0x10);
    uint32_t count = (remaining < requested) ? remaining : requested;

    if (WIN32(ReadFile, FIELD(uint32_t, self, -0x34), buffer, count, &requested, 0) == 0) {
        (void)WIN32(GetLastError);
        return 0;
    }
    uint32_t got = requested;
    FIELD(uint32_t, self, -0x10) = FIELD(uint32_t, self, -0x10) - got;
    return got;
}

/* adjustor thunk: shifts `this` by the offset stored just before it, then tail-calls the target method */
GAME_FN(0x493590, THISCALL, uint32_t, Mp3File_RewindThunk, (uint32_t self)) {
    return CALL(Mp3File_Rewind, self - *(uint32_t *)(self - 4));
}

/* seek the underlying file to the stored position, then sync the cached position */
GAME_FN(0x4935a0, THISCALL, int32_t, Mp3File_Rewind, (uint8_t *self)) {
    /* this is the trailing base subobject, so the Mp3File's own fields sit at negative offsets */
    if (FIELD(uint8_t, self, -0x38) == 0)
        return -1;
    WIN32(SetFilePointer,
             FIELD(uint32_t, self, -0x34),  /* hFile */
             FIELD(uint32_t, self, -0x8),   /* lDistanceToMove */
             0,                             /* lpDistanceToMoveHigh */
             0);                            /* FILE_BEGIN */
    FIELD(uint32_t, self, -0x10) = FIELD(uint32_t, self, -0xc);
    return 0;
}

/* seeks forward in the mp3 file, relative to the data start the header records */
GAME_FN(0x4935d0, THISCALL, uint32_t, Mp3File_Seek, (uint8_t *self, uint32_t distance)) {
    uint32_t header = *(uint32_t *)(self - 4);
    uint8_t *file = self - header;
    if (distance == 0)
        return 0;
    if (*(uint8_t *)(file - 0x38) == 0)
        return 0xffffffff;
    *(uint32_t *)(file - 0x10) = *(uint32_t *)(file - 0x10) - distance;
    return WIN32(SetFilePointer, *(uint32_t *)(file - 0x34), distance, 0, 1);
}

/* adjusts the this pointer past an embedded header and tail-calls the real method */
GAME_FN(0x493620, THISCALL, uint32_t, Mp3File_TellThunk, (uint32_t self)) {
    uint32_t header = *(uint32_t *)(self - 4);
    return CALL(Mp3File_Tell, self - header);
}

/* returns the current file position relative to a stored base offset */
GAME_FN(0x493630, THISCALL, uint32_t, Mp3File_Tell, (uint8_t *self)) {
    uint32_t handle = *(uint32_t *)(self - 0x34);
    uint32_t pos = WIN32(SetFilePointer, handle, 0, 0, 1);
    return pos - *(uint32_t *)(self - 0x8);
}

/* returns the address of the format header of the real object */
GAME_FN(0x493650, THISCALL, int32_t, Mp3File_GetFormat, (uint8_t *self)) {
    uint32_t base = (uint32_t)self - *(uint32_t *)(self - 4);
    return (int32_t)(base - 0x30);
}

/* returns a field of an object found via an offset stored just before `this` */
GAME_FN(0x493670, THISCALL, uint32_t, Mp3File_GetDataSize, (uint8_t *self)) {
    uint32_t header = *(uint32_t *)(self - 4);
    return *(uint32_t *)(self - header - 0xc);
}
