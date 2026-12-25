#include "../decomp.h"

/* sets the object's vtable pointer, then tail-calls the base initializer at 0x546820 */
GAME_FN(0x5462f0, THISCALL, uint32_t, sub_5462f0, (uint32_t *self))
{
    *self = STR(0x5dc8b4, "PcT");
    return CALL(sub_546820, self);
}
