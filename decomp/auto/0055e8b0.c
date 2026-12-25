#include "../types/sound.h"

/* string-like object: releases its sub-object, then erases the first min(len, global) chars of the buffer */
GAME_FN(0x55e8b0, THISCALL, uint32_t, Sound_Unload, (Sound *self)) {
    if (self->buffer == 0) return 0;
    uint32_t *vtbl = (uint32_t *)self->vtbl;
    if ((uint8_t)CALL_THIS(vtbl[SOUND_IS_PLAYING / 4], self) != 0) {
        vtbl = (uint32_t *)self->vtbl;
        CALL_THIS(vtbl[SOUND_FADE_OUT / 4], self);
    }
    if (self->buffer != 0) {
        uint32_t *soundBuffer = (uint32_t *)self->buffer;
        CALL_STD(((uint32_t *)soundBuffer[0])[2], soundBuffer);
        self->buffer = 0;
    }

    /* detach the name's text and assign it back, so the string owns a private copy */
    char *text = (char *)self->name.text;
    uint8_t users;
    uint32_t count = String_NoPosition;
    if (text != 0 && (users = ((uint8_t *)text)[-1]) != 0 && users != 0xff) {
        const char *p = text;
        uint32_t len = 0;
        ((uint8_t *)text)[-1] = (uint8_t)(users - 1);
        self->name.text = 0;
        self->name.length = 0;
        self->name.room = 0;
        while (p[len] != 0) len++;
        CALL(String_AssignN, &self->name, text, len);
    }
    uint32_t length = self->name.length;
    if (length < count) count = length;
    if (count == 0) return 0;
    CALL(Mem_MoveBytes, self->name.text, self->name.text + count, length - count);
    uint32_t rest = self->name.length - count;
    if (rest > 0xfffffffd) CALL(String_ThrowLengthError);
    text = (char *)self->name.text;
    if (text != 0 && (users = ((uint8_t *)text)[-1]) != 0 && users != 0xff) {
        if (rest == 0) {
            ((uint8_t *)text)[-1] = (uint8_t)(users - 1);
            CALL(String_Tidy, &self->name, 0);
            return 0;
        }
        CALL(String_Grow, &self->name, rest);
    } else {
        if (rest == 0) {
            if (text == 0) return 0;
            self->name.length = 0;
            *(uint8_t *)text = 0;
            return 0;
        }
        if (self->name.room < rest) CALL(String_Grow, &self->name, rest);
    }
    self->name.length = rest;
    ((uint8_t *)self->name.text)[rest] = 0;
    return 0;
}
