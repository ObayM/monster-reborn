#include "../decomp.h"

/* reads an 8-byte record from a stream/buffer, validates it (unless skip flag), then processes it */
GAME_FN(0x44a550, THISCALL, uint32_t, sub_44a550, (uint8_t *self, uint32_t skip)) {
    uint8_t buf[8];
    int i;
    if (FIELD(uint8_t, self, 0x28) == 0) {
        buf[0] = 1;
        FIELD(uint32_t, buf, 4) = 0;
        if (FIELD(uint8_t, self, 0x28) == 0) {
            i = 0;
            do {
                uint32_t pos = FIELD(uint32_t, self, 0x2c);
                FIELD(uint32_t, self, 0x2c) = pos + 1;
                buf[i] = FIELD(uint8_t, FIELD(uint32_t, self, 0x1c), pos);
                i++;
            } while (i < 8);
        } else {
            i = 0;
            do {
                CALL(CharVec_Insert, self + 0x18, FIELD(uint32_t, self, 0x20), (uint32_t)(buf + i));
                i++;
            } while (i < 8);
        }
        if ((uint8_t)skip == 0) {
            if (CALL(Key_NotEqual, GAME_VAR(uint32_t, 0x5f32f0), (uint32_t)buf) != 0) {
                return 10;
            }
        }
    } else {
        uint32_t dst = GAME_VAR(uint32_t, 0x5f32f0) + 4;
        if (FIELD(uint8_t, self, 0x28) == 0) {
            i = 0;
            do {
                uint32_t pos = FIELD(uint32_t, self, 0x2c);
                FIELD(uint32_t, self, 0x2c) = pos + 1;
                FIELD(uint8_t, dst, i) = FIELD(uint8_t, FIELD(uint32_t, self, 0x1c), pos);
                i++;
            } while (i < 8);
        } else {
            i = 0;
            do {
                CALL(CharVec_Insert, self + 0x18, FIELD(uint32_t, self, 0x20), dst + i);
                i++;
            } while (i < 8);
        }
    }
    CALL(Stream_XferRecord, (uint32_t)(self + 0x14), 0xa54e60);
    if (FIELD(uint8_t, self, 0x28) == 0) {
        if (CALL(Deck_RemoveForbidden) != 0) {
            return 0xb;
        }
    }
    return 0;
}
