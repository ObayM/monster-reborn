#include "../decomp.h"

/* CRT heap init: allocate initial 0x140-byte region block and reset heap bookkeeping */
GAME_FN(0x5ca285, CDECLCALL, uint32_t, sub_5ca285_5ca285, (void)) {
    void *p = (void *)CALL_STD(GAME_VAR(uint32_t, 0x5da164), GAME_VAR(uint32_t, 0xa596fc), 0, 0x140);
    GAME_VAR(void *, 0xa596f8) = p;
    if (p == NULL) {
        return 0;
    }
    GAME_VAR(uint32_t, 0xa596f0) = 0;
    GAME_VAR(uint32_t, 0xa596f4) = 0;
    GAME_VAR(void *, 0xa596ec) = p;
    GAME_VAR(uint32_t, 0xa596e4) = 0x10;
    return 1;
}
