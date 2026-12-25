#include "../decomp.h"

/* unpacks bitfields from an object and forwards them to Question_Tribute, always returning 1 */
GAME_FN(0x57d870, CDECLCALL, uint32_t, sub_57d870, (uint32_t param_1)) {
    uint16_t w = *(uint16_t *)(param_1 + 0x10);
    uint32_t arg1 = *(uint8_t *)(param_1 + 2) & 1;
    uint32_t arg2 = ((((uint32_t)w >> 9) & 0xf) << 8) | (((uint32_t)w >> 8) & 1);
    CALL(Question_Tribute, arg1, arg2, 1);
    return 1;
}
