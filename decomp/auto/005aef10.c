#include "../decomp.h"

/* 2 if 5699a0 finds card 0x59a, 1 if nobody has it */
GAME_FN(0x5aef10, CDECLCALL, uint32_t, Check_5aef10, (uint32_t a))
{
    if (CALL(Field_CountActive, a, 0x59a)) return 2;
    int32_t n = CALL(Player_CountCardsWithId_56d2c0, a, 0x59a);
    return (int32_t)(n + CALL(Grave_CountKind, a, 0x59a)) <= 0;
}
