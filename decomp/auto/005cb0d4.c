#include "../decomp.h"

/* the C runtime's _flushall */
GAME_FN(0x5cb0d4, CDECLCALL, uint32_t, Crt_FlushAll, (void)) { return CALL(Crt_FlushAllStreams, 1); }
