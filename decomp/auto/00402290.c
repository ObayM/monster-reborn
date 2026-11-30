#include "../decomp.h"

/* returns pointer to 64-byte object entry at index */
GAME_FN(0x402290, CDECLCALL, uint32_t, sub_402290, (uint32_t id)) {
    uint32_t base = CALL_THIS(0x542220, (uint32_t *)0x5f25a8);
    return base + ((id & 0xffff) * 0x40);
}
