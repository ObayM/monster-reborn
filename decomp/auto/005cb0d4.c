#include "../decomp.h"

/* the C runtime's _flushall */
GAME_FN(0x5cb0d4, CDECLCALL, uint32_t, FlushAllFiles_5cb0d4, (void)) { return CALL(FlushAll_5cb0dd, 1); }
