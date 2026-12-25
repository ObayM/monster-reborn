#include "../decomp.h"

/* 2 on the field, 1 nowhere, 0 may still come */
GAME_FN(0x5aef10, CDECLCALL, uint32_t, Cpu_CheckRapidFireMagician, (uint32_t a))
{
    if (CALL(Field_CountActive, a, 0x59a)) return 2;
    int32_t n = CALL(Hand_CountKind, a, 0x59a);
    return (int32_t)(n + CALL(Grave_CountKind, a, 0x59a)) <= 0;
}
