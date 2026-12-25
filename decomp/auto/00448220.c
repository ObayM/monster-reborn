#include "../decomp.h"

/* builds a concatenated string into dst from this->0x288, a constant, and this->0x2c4 */
GAME_FN(0x448220, THISCALL, uint32_t, BuildString_448220, (uint8_t *self, uint32_t dst)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t third;

    third = FIELD(uint32_t, self, 0x2c4);
    FIELD(uint32_t, frame, 4) = 0;
    if (third == 0) {
        third = ADDR(String_Empty);
    }

    uint32_t tmp = CALL(String_ConcatCStr_404300,
        (uint32_t)(frame + 8),
        (uint32_t)(self + 0x288),
        (uint32_t)(const char *)0x5eb634
    );

    CALL(String_ConcatCStr_404300, dst, tmp, third);

    uint8_t *data = *(uint8_t **)(frame + 0xc);
    if (data != 0) {
        uint8_t *ref = data - 1;
        uint8_t count = *ref;
        if (count != 0 && count != 0xff) {
            *ref = (uint8_t)(count - 1);
            return dst;
        }
        CALL(Mem_Free, (uint32_t)ref);
    }

    return dst;
}
