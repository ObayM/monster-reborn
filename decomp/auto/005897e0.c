#include "../decomp.h"

GAME_FN(0x5897e0, CDECLCALL, uint16_t, Run_ShareThePain, (uint8_t *p)) {
    if ((p[4] & 4) == 0) {
        uint32_t b = (*(volatile uint8_t *)(p + 2)) & 1;
        if (CALL(Field_CountTributes, 1u - b, 0xffffffffu) != 0) {
            uint32_t b2 = (*(volatile uint8_t *)(p + 2)) & 1;
            (void)CALL(Question_Tribute, 1u - b2, 0xffffu, 1u);
        }
    }
    return 0;
}
