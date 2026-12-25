#include "../decomp.h"

/* Version stamp and my deck from the stream. */
GAME_FN(0x44a550, THISCALL, uint32_t, DeckStore_ReadMyDeck, (uint8_t *self, uint32_t skip)) {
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
                CALL(Vector_InsertByte, self + 0x18, FIELD(uint32_t, self, 0x20), (uint32_t)(buf + i));
                i++;
            } while (i < 8);
        }
        if ((uint8_t)skip == 0) {
            if (CALL(CryptHeader_Differs, RunStamp_Instance, (uint32_t)buf) != 0) {
                return 10;
            }
        }
    } else {
        uint32_t dst = RunStamp_Instance + 4;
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
                CALL(Vector_InsertByte, self + 0x18, FIELD(uint32_t, self, 0x20), dst + i);
                i++;
            } while (i < 8);
        }
    }
    CALL(Stream_XferDeck, (uint32_t)(self + 0x14), 0xa54e60);
    if (FIELD(uint8_t, self, 0x28) == 0) {
        if (CALL(Deck_RemoveForbidden) != 0) {
            return 0xb;
        }
    }
    return 0;
}
