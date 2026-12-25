#include "../decomp.h"

/* Computes a position in milliseconds from the cursor and stream state, falling back to the stored position. */
GAME_FN(0x490d60, THISCALL, int32_t, Music_GetPositionMs, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t play_cursor, read_offset, played, bytes_played, position;
    uint32_t *dsound_buffer = FIELD(uint32_t *, self, -0x18);

    if (dsound_buffer != NULL) {
        CALL_STD(((uint32_t *)*dsound_buffer)[4], dsound_buffer, frame + 0x10, frame + 0xc);

        {
            uint32_t *stream = FIELD(uint32_t *, self, -0x1c);
            read_offset = CALL_THIS(((uint32_t *)*stream)[4], stream);
        }

        play_cursor = FIELD(uint32_t, frame, 0x10);
        bytes_played = FIELD(uint32_t, self, -0x10);
        FIELD(uint32_t, frame, 0xc) = read_offset;

        if (read_offset < play_cursor) {
            uint32_t *stream = FIELD(uint32_t *, self, -0x1c);
            played = CALL_THIS(((uint32_t *)*stream)[6], stream) + (read_offset - play_cursor);
        } else if (read_offset > play_cursor) {
            played = read_offset - play_cursor;
        } else {
            if (FIELD(uint8_t, self, -0x55) == 0)
                return FIELD(int32_t, self, -0x54);
            {
                uint32_t *stream = FIELD(uint32_t *, self, -0x1c);
                played = CALL_THIS(((uint32_t *)*stream)[6], stream);
            }
        }

        {
            uint32_t *reader = FIELD(uint32_t *, self, -0x3c);
            position = CALL_THIS(((uint32_t *)*reader)[0xb], reader, FIELD(int32_t, self, -0x54));
        }

        bytes_played = bytes_played - played;
        position = (uint32_t)(position + bytes_played) % FIELD(uint32_t, self, -8);

        {
            uint8_t *vbtable = FIELD(uint8_t *, self, -0x5c);
            uint8_t *music_base = (uint8_t *)(FIELD(uint32_t, vbtable, 4) + (uint32_t)self - 0x5c);
            uint32_t *vtable = *(uint32_t **)music_base;
            uint8_t *format = (uint8_t *)CALL_THIS(vtable[0xa], music_base);

            if (format != NULL && FIELD(uint32_t, format, 8) != 0) {
                uint32_t milliseconds = WIN32(MulDiv, position, 1000, FIELD(uint32_t, format, 8));
                return (int32_t)milliseconds;
            }
        }
    }

    return FIELD(int32_t, self, -0x54);
}
