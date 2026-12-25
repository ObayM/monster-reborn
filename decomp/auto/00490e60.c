#include "../decomp.h"

/* Releases the DirectSound buffer, the audio reader and the stream buffer, then clears the flag bytes. */
GAME_FN(0x490e60, THISCALL, uint32_t, Music_Close, (uint8_t *self)) {
    uint32_t vbtable = FIELD(uint32_t, self, -0x5c);
    uint32_t base_offset = FIELD(uint32_t, vbtable, 4);
    uint8_t *music = (uint8_t *)(base_offset + (uint32_t)self - 0x5c);
    uint32_t *music_vtable = (uint32_t *)FIELD(uint32_t, music, 0);
    CALL_THIS(music_vtable[2], music, 0);

    uint32_t *dsound_buffer = (uint32_t *)FIELD(uint32_t, self, -0x18);
    if (dsound_buffer != 0) {
        uint32_t buffer = dsound_buffer[0];
        CALL_THIS(((uint32_t *)buffer)[2], buffer, (uint32_t)dsound_buffer);
        FIELD(uint32_t, self, -0x18) = 0;
    }
    uint32_t *reader = (uint32_t *)FIELD(uint32_t, self, -0x3c);
    if (reader != 0) {
        CALL_THIS(((uint32_t *)reader[0])[1], reader);
        FIELD(uint32_t, self, -0x3c) = 0;
    }
    uint32_t *stream = (uint32_t *)FIELD(uint32_t, self, -0x1c);
    if (stream != 0) {
        CALL_THIS(((uint32_t *)stream[0])[0], stream, 1);
        FIELD(uint32_t, self, -0x1c) = 0;
    }
    FIELD(uint8_t, self, -0x55) = 0;
    FIELD(uint8_t, self, -0x56) = 0;
    return 0;
}
