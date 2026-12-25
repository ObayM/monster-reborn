#include "../decomp.h"

GAME_FN(0x569cd0, CDECLCALL, int32_t, Field_CountInPosition, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    int32_t count = 0;
    uint8_t *rec = (uint8_t *)ADDR(Place_Card) + (param1 & 1) * 3396;
    int32_t n = 5;

    do {
        uint32_t f0 = *(uint32_t *)rec;
        if ((f0 & 0xfff) != 0) {
            uint16_t f6 = *(uint16_t *)(rec + 0x6);
            if ((f6 & 2) != 0 && (uint16_t)(f6 & 1) == (uint16_t)param3) {
                uint32_t id = CALL(Card_Kind, f0 & 0xfff);
                if ((uint16_t)id == (uint16_t)param2) {
                    count = count + 1;
                }
            }
        }
        rec += 0x90;
        n = n - 1;
    } while (n != 0);

    return count;
}
