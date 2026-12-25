#include "../decomp.h"

/* the runtime's test for the Pentium's faulty division */
GAME_FN(0x5c7396, CDECLCALL, uint32_t, Crt_HasDivideBug, (void))
{
    double y = Crt_DivideTestDivisor, x = Crt_DivideBugX;
    volatile double rest = x - (x87)x / y * y;
    return rest > Crt_DivideBugEpsilon;
}
