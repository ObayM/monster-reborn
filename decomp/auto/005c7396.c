#include "../decomp.h"

/* the runtime's test for the Pentium's faulty division */
GAME_FN(0x5c7396, CDECLCALL, uint32_t, HasDivideBug_5c7396, (void))
{
    double y = GAME_VAR(double, 0x5dde30), x = GAME_VAR(double, 0x5dde28);
    volatile double rest = x - (long double)x / y * y;
    return rest > GAME_VAR(double, 0x5dcca0);
}
