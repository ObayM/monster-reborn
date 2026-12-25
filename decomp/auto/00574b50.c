#include "../decomp.h"

GAME_FN(0x574b50, CDECLCALL, void, Field_DropLinksTo, (uint8_t a, uint8_t b)) {
    uint32_t packed = ((uint32_t)b << 8) | (uint32_t)a;
    int32_t i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            CALL(Place_DropLink, i, j, packed, 1);
        }
    }
}
