#include "../decomp.h"

/* packs two small fields into the bitfield word at 0xa57810, stores two more 16-bit values, then tail-calls 0x5bccc0 */
GAME_FN(0x5bcc70, CDECLCALL, uint32_t, sub_5bcc70_5bcc70, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint32_t cur = GAME_VAR(uint32_t, 0xa57810);
    uint32_t v = ((((p2 & 0x3f) << 1) | (p1 & 1)) << 2) | (cur & 0xfe03);
    GAME_VAR(uint16_t, 0xa57814) = (uint16_t)p4;
    GAME_VAR(uint16_t, 0xa57810) = (uint16_t)v;
    GAME_VAR(uint16_t, 0xa57812) = (uint16_t)p3;
    return CALL_CDECL(0x5bccc0);
}
