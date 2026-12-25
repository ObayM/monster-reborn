/* Reading RIFF wave files */
#include "../types/audio_reader.h"
#include "../types/game_file.h"

/* Opens path with a fresh reader of one kind; a reader that declines the path deletes itself. */
static uint32_t open_with_or_delete(uint32_t reader, uint32_t path)
{
    if ((uint8_t)CALL_THIS((*(uint32_t **)reader)[1], reader, path) != 0)
        return reader;
    if (reader != 0)
        CALL_THIS((*(uint32_t **)reader)[2], reader, 1);
    return 0;
}

/* Opens a path with the first raw file reader that accepts it. */
GAME_FN(0x4924e0, CDECLCALL, uint32_t, WavFile_OpenAny, (uint32_t path)) {
    uint32_t reader = open_with_or_delete(CALL(WavFile_Create), path);
    if (reader != 0)
        return reader;
    return open_with_or_delete(CALL(Mp3File_Create), path);
}

GAME_EMPTY_INIT(0x492540, WavFile_StaticInit)

/* allocates a WavFile, constructs it and returns the pointer callers use as this */
GAME_FN(0x492570, CDECLCALL, uint32_t, WavFile_Create, (void)) {
    WavFile *file = (WavFile *)CALL(Mem_Alloc, sizeof(WavFile));
    if (file == NULL) {
        return 0;
    }
    file->vbtable = ADDR(WavFile_Vbtable);
    file->base_vtbl = ADDR(WavFile_BaseVtable);
    file->name.alloc = 0;
    String_Reset(&file->name);
    file->format = NULL;
    CALL(GameFile_Construct, file->file);
    uint32_t off = FIELD(uint32_t, file->vbtable, 4);
    FIELD(uint32_t, file, off) = ADDR(WavFile_Vtable);
    off = FIELD(uint32_t, file->vbtable, 4);
    FIELD(uint32_t, file, off - 4) = off - 0x54;
    off = FIELD(uint32_t, file->vbtable, 4);
    return (uint32_t)((uint8_t *)file + off);
}

/* sets the object's vtable pointer to WavFile_BaseVtable */
GAME_FN(0x492630, THISCALL, void, WavFile_ConstructBase, (uint32_t *self)) {
    self[0] = ADDR(WavFile_BaseVtable);
}

/* sets vtable and optionally frees the object */
GAME_FN(0x492640, THISCALL, uint32_t *, WavFile_DeleteBase, (uint32_t *self, uint32_t flags)) {
    self[0] = ADDR(WavFile_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}

GAME_EMPTY_INIT(0x492660, WavFile_StaticInitExit)

/* adjusts the this pointer by the 32-bit value stored just before it, then tail-calls WavFile_Close */
GAME_FN(0x492690, THISCALL, uint32_t, WavFile_CloseThunk, (uint32_t self)) {
    uint32_t adjusted = self - *(uint32_t *)(self - 4);
    return CALL(WavFile_Close, adjusted);
}

/* closes the embedded file and frees the wave format; the low byte of the result is always 1 */
GAME_FN(0x4926a0, THISCALL, uint32_t, WavFile_Close, (uint8_t *self)) {
    WavFile *wav = (WavFile *)(self - 0x54);
    VCALL(wav->file, GAMEFILE_CLOSE);
    uint32_t freed = 0;
    if (wav->format != NULL) {
        freed = CALL(Crt_Free, wav->format);
        wav->format = NULL;
    }
    /* the upper bytes are whatever Crt_Free left in eax */
    return (freed & 0xffffff00u) | 1;
}

/* adjusts this by the vtordisp word at -4 and tail-jumps to the real virtual method */
GAME_FN(0x4926d0, THISCALL, uint32_t, WavFile_OpenThunk, (uint8_t *self, const char *name)) {
    uint8_t *adjusted = self - *(int32_t *)(self - 4);
    guest_shift(8);   /* a jmp */
    return CALL(WavFile_Open, adjusted, name);
}

/* The RIFF chunk tags, stored little-endian */
enum {
    CHUNK_RIFF = 0x46464952,
    CHUNK_WAVE = 0x45564157,
    CHUNK_FMT = 0x20746d66,
    CHUNK_DATA = 0x61746164,
};

/* Lets go of a string's text: the byte in front counts who else uses it */
static void ReleaseText(uint8_t *text) {
    if (text) {
        uint8_t *users = text - 1;
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
}

/* Opens a WAV file through the stream object at this-0x34 and parses the RIFF/WAVE "fmt " and "data" chunks */
GAME_FN(0x4926e0, THISCALL, uint8_t, WavFile_Open, (uint8_t *self, const char *name)) {
    String *name_string = (String *)(self - 0x50);
    uint8_t *stream = self - 0x34;
    uint32_t name_len = 0;
    String mode;
    String open_error;
    uint32_t chunk_tag, chunk_size, open_result, error_message[4];
    const char *mode_text = (const char *)STR(0x5ec944, "rb");
    uint32_t mode_text_len = 0;

    while (name[name_len]) name_len++;
    if ((uint8_t)CALL(String_Reserve, name_string, name_len, 1)) {
        uint8_t *text = (uint8_t *)name_string->text;
        uint32_t i;
        for (i = 0; i < name_len; i++) text[i] = (uint8_t)name[i];
        name_string->length = name_len;
        name_string->text[name_len] = 0;
    }

    mode.alloc = (uint8_t)(uint32_t)(uintptr_t)name;
    while (mode_text[mode_text_len]) mode_text_len++;
    String_Reset(&mode);
    CALL(String_AssignN, &mode, mode_text, mode_text_len);

    open_result = VCALL(stream, 0, name_string, &mode);
    ReleaseText((uint8_t *)mode.text);

    if (open_result != 0) {
        uint32_t joined;
        joined = CALL(String_ConcatCStrString, &open_error, STR(0x5ec930, "kmMmioFile::open "), name_string);
        CALL(String_ConcatCStr, error_message, joined, 0x5ec910);
        CALL_THIS(AT_String_ReleaseRef, 0x5f6d6c, error_message[0], error_message[1], error_message[2], error_message[3]);
        ReleaseText((uint8_t *)open_error.text);
        return 1;
    }

    VCALL(stream, 0x44, &chunk_tag, 4);
    if (chunk_tag != CHUNK_RIFF) {
        VCALL(stream, 0xc);
        return 0;
    }
    VCALL(stream, 0x44, &chunk_size, 4);
    VCALL(stream, 0x44, &chunk_tag, 4);
    if (chunk_tag != CHUNK_WAVE) {
        VCALL(stream, 0xc);
        return 0;
    }

    for (;;) {
        VCALL(stream, 0x44, &chunk_tag, 4);
        VCALL(stream, 0x44, &chunk_size, 4);
        if (chunk_tag == CHUNK_FMT) {
            uint32_t format_room = chunk_size;
            uint32_t format;
            if (format_room < 0x12) format_room = 0x12;
            format = CALL(Crt_Calloc, 1, format_room);
            FIELD(uint32_t, self, -0x3c) = format;
            VCALL(stream, 0x44, format, chunk_size);
            format = FIELD(uint32_t, self, -0x3c);
            if (FIELD(uint16_t, format, 0x10) == 0) {
                FIELD(uint16_t, format, 0x10) = 0x12;
            }
        } else if (chunk_tag == CHUNK_DATA) {
            break;
        } else {
            VCALL(stream, 0x10, chunk_size);
        }
    }

    FIELD(uint32_t, self, -0x40) = chunk_size;
    FIELD(uint32_t, self, -0x38) = VCALL(stream, 0x14);
    if (FIELD(uint32_t, self, -0x3c) != 0 && FIELD(uint32_t, self, -0x40) != 0) {
        return 1;
    }
    return 0;
}

/* virtual-base delete thunk: steps back to the whole WavFile, destroys it and frees it when bit 0 of the flags asks for it */
GAME_FN(0x492af0, THISCALL, uint32_t, WavFile_DeleteThunk, (uint32_t self, uint32_t flags)) {
    uint32_t vbase = self - *(uint32_t *)(uintptr_t)(self - 4);
    uint32_t wav = vbase - 0x54;

    CALL(WavFile_Destruct, vbase);
    *(uint32_t *)(uintptr_t)vbase = ADDR(WavFile_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, wav);
    }
    return wav;
}

/* Tears down a WavFile through its virtual base, including its GameFile member and file name. */
GAME_FN(0x492b30, THISCALL, void, WavFile_Destruct, (uint8_t *self)) {
    uint32_t *vbtable = FIELD(uint32_t *, self, -0x54);
    uint32_t base_offset = vbtable[1];
    FIELD(uint32_t, self, base_offset - 0x54) = ADDR(WavFile_Vtable);

    vbtable = FIELD(uint32_t *, self, -0x54);
    base_offset = vbtable[1];
    FIELD(uint32_t, self, base_offset - 0x58) = base_offset - 0x54;

    vbtable = FIELD(uint32_t *, self, -0x54);
    base_offset = vbtable[1];
    {
        uint8_t *reader = self + base_offset - 0x54;
        uint32_t destructor = *(uint32_t *)reader;
        CALL_THIS(*(uint32_t *)destructor, reader);
    }

    CALL(GameFile_Destruct, self - 0x34);

    {
        uint8_t *text = FIELD(uint8_t *, self, -0x4c);
        if (text != NULL) {
            uint8_t *users = text - 1;
            uint8_t count = *users;
            if (count == 0 || count == 0xff) {
                CALL(Mem_Free, users);
            } else {
                *users = (uint8_t)(count - 1);
            }
        }
    }
    FIELD(uint32_t, self, -0x4c) = 0;
    FIELD(uint32_t, self, -0x48) = 0;
    FIELD(uint32_t, self, -0x44) = 0;
}

/* virtual-base adjustor thunk: steps back to the GameFile part and forwards to its virtual Read */
GAME_FN(0x492bd0, THISCALL, uint32_t, WavFile_Read, (uint8_t *self, uint32_t buffer, uint32_t size)) {
    GameFile *file = (GameFile *)(self - *(uint32_t *)(self - 4) - 0x34);
    return VCALL(file, GAMEFILE_READ, buffer, size);
}

/* virtual-base adjustor thunk, tail-calling WavFile_Rewind */
GAME_FN(0x492c00, THISCALL, uint32_t, WavFile_RewindThunk, (uint32_t self)) {
    uint32_t vbase = self - *(uint32_t *)(uintptr_t)(self - 4);
    return CALL(WavFile_Rewind, vbase);
}

/* rewinds the underlying file and seeks back to where the data chunk starts */
GAME_FN(0x492c10, THISCALL, uint32_t, WavFile_Rewind, (void *self)) {
    GameFile *file = (GameFile *)((uint8_t *)self - 0x34);
    WavFile *wav = (WavFile *)((uint8_t *)self - 0x54);

    VCALL(file, GAMEFILE_REWIND);
    return VCALL(file, GAMEFILE_SEEK, wav->data_start);
}

/* virtual-base adjustor thunk: steps back to the GameFile part and forwards to its virtual Seek */
GAME_FN(0x492c30, THISCALL, uint32_t, WavFile_SeekThunk, (uint8_t *self, uint32_t position)) {
    GameFile *file = (GameFile *)(self - (uint32_t)*(int32_t *)(self - 4) - 0x34);
    return VCALL(file, GAMEFILE_SEEK, position);
}

/* virtual-base adjustor thunk, tail-calling WavFile_Tell */
GAME_FN(0x492c60, THISCALL, uint32_t, WavFile_TellThunk, (uint32_t self)) {
    uint32_t vbase = self - *(uint32_t *)(uintptr_t)(self - 4);
    guest_shift(4);   /* a jmp */
    return CALL(WavFile_Tell, vbase);
}

/* Position inside the data chunk. */
GAME_FN(0x492c70, THISCALL, int32_t, WavFile_Tell, (void *self)) {
    GameFile *file = (GameFile *)((uint8_t *)self - 0x34);
    WavFile *wav = (WavFile *)((uint8_t *)self - 0x54);
    int32_t position = (int32_t)VCALL(file, GAMEFILE_TELL);
    return position - (int32_t)wav->data_start;
}

/* the WAVEFORMATEX the file was opened with */
GAME_FN(0x492c90, THISCALL, uint32_t, WavFile_GetFormat, (uint8_t *self)) {
    WavFile *wav = (WavFile *)(self - *(uint32_t *)(self - 4) - 0x54);
    return (uint32_t)wav->format;
}

/* size of the data chunk */
GAME_FN(0x492cb0, THISCALL, uint32_t, WavFile_GetDataSize, (void *self)) {
    WavFile *wav = (WavFile *)((uint8_t *)self - *(uint32_t *)((uint8_t *)self - 4) - 0x54);
    return wav->data_size;
}
