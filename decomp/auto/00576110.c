#include "../decomp.h"

/* posts event 0x90 with three packed bitfields assembled from the stack arguments */
GAME_FN(0x576110, CDECLCALL, uint32_t, sub_576110,
        (uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6,
         uint32_t p7, uint32_t p8, uint32_t p9)) {
    uint32_t a4  = p3 & 0xFF;
    uint32_t a8  = p4 & 0xFF;
    uint32_t a0c = p5 & 0xFF;
    uint32_t a10 = p6 & 0xFF;
    uint32_t a14 = p7 & 0xFF;
    uint32_t a18 = p8 & 0xFF;
    uint32_t a1c = p9 & 0xFF;

    uint32_t arg4 = ((a1c << 8) | a18) & 0xFFFFu;
    uint32_t arg3 = ((((a14 & 0x7Fu) << 1) | (a10 & 1u))) & 0xFFFFu;
    uint32_t arg2 = ((((a8 & 0x7Fu) | ((a0c << 7) & 0xFFFFu)) << 1) | (a4 & 1u)) & 0xFFFFu;

    return CALL(Event_Post_5b9170, 0x90, arg2, arg3, arg4);
}
