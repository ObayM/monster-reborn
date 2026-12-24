#include "../decomp.h"

/* updates a global 4x16-bit parameter block, sets a status bit, and forwards the values to sub_449d50 */
GAME_FN(0x5b93f0, CDECLCALL, uint32_t, sub_5b93f0, (uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    uint16_t buf[4];
    uint32_t flags;

    GAME_VAR(uint16_t, 0xa58294) = (uint16_t)(GAME_VAR(uint16_t, 0xa58294) & 0xff00);

    flags = GAME_VAR(uint32_t, 0xa58260);
    GAME_VAR(uint16_t, 0xa5828c) = (uint16_t)a;
    buf[0] = (uint16_t)a;
    flags |= 0x80;

    GAME_VAR(uint16_t, 0xa5828e) = (uint16_t)b;
    GAME_VAR(uint16_t, 0xa58290) = (uint16_t)c;
    GAME_VAR(uint16_t, 0xa58292) = (uint16_t)d;
    GAME_VAR(uint32_t, 0xa58260) = flags;

    buf[1] = (uint16_t)b;
    buf[2] = (uint16_t)c;
    buf[3] = (uint16_t)d;
    return CALL_CDECL(0x449d50, buf);
}
