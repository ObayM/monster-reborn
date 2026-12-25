#include "../types/std.h"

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
        uint8_t *text = name_string->text;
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
    ReleaseText(mode.text);

    if (open_result != 0) {
        uint32_t joined;
        joined = CALL(String_ConcatCStrString, &open_error, STR(0x5ec930, "kmMmioFile::open "), name_string);
        CALL(String_ConcatCStr, error_message, joined, 0x5ec910);
        CALL_THIS(AT_String_ReleaseRef, 0x5f6d6c, error_message[0], error_message[1], error_message[2], error_message[3]);
        ReleaseText(open_error.text);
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
