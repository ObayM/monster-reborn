#include "../decomp.h"

/* plain fopen: same as the shared one with share flag 0x40 */
GAME_FN(0x5c5aeb, CDECLCALL, uint32_t, Crt_FOpen, (uint32_t path, uint32_t mode)) {
    return CALL(Crt_FOpenShared, path, mode, 0x40);
}
