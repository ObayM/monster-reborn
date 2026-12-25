#include "../types/music.h"

/* sets the looping flag under a lock and forwards it to the audio reader */
GAME_FN(0x491040, THISCALL, uint32_t, Music_SetLooping, (uint8_t *self, uint32_t value)) {
    Music *object = (Music *)(self - 0x6c);
    CALL(Lockable_Enter, ADDR(MusicLock));
    object->looping = (uint8_t)value;
    uint32_t reader = object->reader;
    if (reader != 0)
        VCALL(reader, 0x1c, value);
    return CALL(Lockable_Leave, ADDR(MusicLock));
}
