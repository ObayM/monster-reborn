#include "../decomp.h"

/* the C runtime's _positive */
GAME_FN(0x5c74a5, CDECLCALL, uint32_t, IsPositive_5c74a5, (const double *value)) { return *value >= GAME_VAR(double, 0x5dde60); }
