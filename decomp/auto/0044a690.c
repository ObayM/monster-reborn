#include "../decomp.h"

/* reads an 8-byte block from the stream/buffer into a global (or a local), then prunes two global u16 lists via a validity check */
GAME_FN(0x44a690, THISCALL, uint32_t, sub_44a690, (uint8_t *self)) {
    int i;
    uint8_t buf[8];

    if (FIELD(uint8_t, self, 0x28) != 0) {
        uint8_t *dst = (uint8_t *)(GAME_VAR(uint32_t, 0x5f32f0) + 4);
        if (FIELD(uint8_t, self, 0x28) != 0) {
            i = 0;
            do {
                CALL(CharVec_Insert, self + 0x18, FIELD(uint32_t, self, 0x20), dst + i);
                i++;
            } while (i < 8);
        } else {
            i = 0;
            do {
                uint32_t pos = FIELD(uint32_t, self, 0x2c);
                i++;
                FIELD(uint32_t, self, 0x2c) = pos + 1;
                dst[i - 1] = FIELD(uint8_t *, self, 0x1c)[pos];
            } while (i < 8);
        }
    } else {
        buf[0] = 1;
        FIELD(uint32_t, buf, 4) = 0;
        if (FIELD(uint8_t, self, 0x28) != 0) {
            i = 0;
            do {
                CALL(Vector_InsertN_45bc20, self + 0x18, FIELD(uint32_t, self, 0x20), 1, buf + i);
                i++;
            } while (i < 8);
        } else {
            i = 0;
            do {
                uint32_t pos = FIELD(uint32_t, self, 0x2c);
                i++;
                FIELD(uint32_t, self, 0x2c) = pos + 1;
                buf[i - 1] = FIELD(uint8_t *, self, 0x1c)[pos];
            } while (i < 8);
        }
    }

    CALL(Stream_XferRecord, self + 0x14, 0xa54f42);

    if (FIELD(uint8_t, self, 0x28) == 0) {
        i = 0;
        if (GAME_VAR(uint16_t, 0xa5501e) != 0) {
            uint16_t *p = (uint16_t *)0xa54f42;
            do {
                if (CALL(Card_LookupTable, (uint32_t)*p) == 0) {
                    uint16_t c = (uint16_t)(GAME_VAR(uint16_t, 0xa5501e) - 1);
                    GAME_VAR(uint16_t, 0xa5501e) = c;
                    *p = ((uint16_t *)0xa54f42)[c];
                }
                i++;
                p++;
            } while (i < (int)GAME_VAR(uint16_t, 0xa5501e));
        }
        i = 0;
        if (GAME_VAR(uint16_t, 0xa55022) != 0) {
            uint16_t *p = (uint16_t *)0xa55000;
            do {
                if (CALL(Card_LookupTable, (uint32_t)*p) == 0) {
                    uint16_t c = (uint16_t)(GAME_VAR(uint16_t, 0xa55022) - 1);
                    GAME_VAR(uint16_t, 0xa55022) = c;
                    *p = ((uint16_t *)0xa55000)[c];
                }
                i++;
                p++;
            } while (i < (int)GAME_VAR(uint16_t, 0xa55022));
        }
    }
    return 0;
}
