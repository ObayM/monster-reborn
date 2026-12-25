#include "../types/music.h"

static inline uint32_t Text_Length(const char *text) {
    volatile const char *scan = text;
    uint32_t length = 0;
    while (scan[length] != 0) length++;
    return length;
}

/* whole words first, then the bytes left over */
static inline void Text_Copy(uint32_t to, const char *from, uint32_t length) {
    uint32_t words = length >> 2;
    uint32_t rest = length & 3;
    volatile uint32_t *to_word = (volatile uint32_t *)(uintptr_t)to;
    volatile const uint32_t *from_word = (volatile const uint32_t *)from;
    while (words != 0) {
        *to_word = *from_word;
        to_word++;
        from_word++;
        words--;
    }
    volatile char *to_byte = (volatile char *)to_word;
    volatile const char *from_byte = (volatile const char *)from_word;
    while (rest != 0) {
        *to_byte = *from_byte;
        to_byte++;
        from_byte++;
        rest--;
    }
}

/* std::string::assign, written out */
static inline void String_Put(String *string, const char *from, uint32_t length) {
    if (length > 0xfffffffd) CALL(String_ThrowLengthError);
    uint8_t *text = (uint8_t *)string->text;
    if (text) {
        uint8_t users = text[-1];
        if (users != 0 && users != 0xff) {
            if (length == 0) {
                text[-1] = users - 1;
                String_Reset(string);
                return;
            }
            goto grow;
        }
    }
    if (length == 0) {
        CALL(String_Tidy, string, 1);
        return;
    }
    if (string->room > 0x1f || string->room < length) {
        CALL(String_Tidy, string, 1);
grow:
        CALL(String_Grow, string, length);
    }
    Text_Copy((uint32_t)string->text, from, length);
    string->length = length;
    string->text[length] = 0;
}

/* Stops what's playing and opens another file. self is the Music's second base */
GAME_FN(0x490a20, THISCALL, uint32_t, Music_OpenFile, (uint8_t *self, const char *path, uint32_t looping)) {
    /* the number in front of self says how far the base has moved */
    Music *music = (Music *)(self - FIELD(uint32_t, self, -4) - 0x6c);
    VCALL(FIELD(uint32_t, music->vbtable, 4) + (uint32_t)music + 0x10, MUSIC_CLOSE);
    music->looping = looping;

    String_Put(&music->path, path, Text_Length(path));

    uint32_t error = CALL(Music_OpenReader, music);
    if (error != 0) {
        music->opened = 0;
        return error & 0xffffff00;
    }
    return 1;
}
