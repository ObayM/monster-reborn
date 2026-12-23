#include "../decomp.h"

/* calls function 0x574890 for a 2x5 grid of indices, passing a packed two-byte value and flag 1 */
GAME_FN(0x574b50, CDECLCALL, void, sub_574b50, (uint8_t a, uint8_t b)) {
    uint32_t packed = ((uint32_t)b << 8) | (uint32_t)a;
    int32_t i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            CALL_CDECL(0x574890, i, j, packed, 1);
        }
    }
}
