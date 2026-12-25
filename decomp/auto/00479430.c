#include "../decomp.h"

/* moves a tagged descriptor from src to dst and clears the source tag */
GAME_FN(0x479430, CDECLCALL, void, AutoPtr_MoveConstruct, (void *dst, void *src)) {
    if (dst) {
        FIELD(uint8_t, dst, 0) = FIELD(uint8_t, src, 0);
        FIELD(uint8_t, src, 0) = 0;
        FIELD(uint32_t, dst, 4) = FIELD(uint32_t, src, 4);
    }
}
